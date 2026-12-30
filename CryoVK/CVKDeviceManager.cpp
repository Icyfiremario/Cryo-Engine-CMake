#include "CVKDeviceManager.h"

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(const VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData)
{
#ifdef DEBUG
    std::cerr << "Validation layer: " << pCallbackData->pMessage << '\n';

    switch (messageSeverity)
    {
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            std::cerr << "Validation layer (info): " << pCallbackData->pMessage << '\n';
            PLOGI << "Validation layer: " << pCallbackData->pMessage;
            break;

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            std::cerr << "Validation layer (error): " << pCallbackData->pMessage << '\n';
            PLOGE << "Validation layer: " << pCallbackData->pMessage;
            break;

        default:
            std::cerr << "Validation layer: " << pCallbackData->pMessage << '\n';
            PLOGD << "Validation layer: " << pCallbackData->pMessage;
            break;
    }

#endif // DEBUG

    return VK_FALSE;
}

VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkDebugUtilsMessengerEXT *pDebugMessenger)
{
    auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");

    if (func != nullptr)
    {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    }
    else
    {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator)
{
    auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");

    if (func != nullptr)
    {
        func(instance, debugMessenger, pAllocator);
    }
}

CVKDeviceManager::CVKDeviceManager(CVKWindow &window) : m_window(window)
{
    // Log CVKDeviceManager init
    PLOGI << "Vulkan device manager initialized.";

    // Create vulkan instance, pick device, create VkDevice Object
    createInstance();
    setupDebugMessenger();
    createSurface();
    findDevices();
}

void CVKDeviceManager::createInstance()
{
    if (enableValidationLayers && !checkValidationLayerSupport())
    {
        //throw std::runtime_error("Validation Layers are not supported!");
        std::cerr << "WARNING: Validation layer support was not found.\n";
        PLOGW << "Validation layer support was not found.";
        enableValidationLayers = false;
    }

    VkApplicationInfo appInfo = {};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "CryoEngine";
    appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.pEngineName = "No engine";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_2;

    VkInstanceCreateInfo createInfo = {};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.flags |= FLAGS;

    const auto extensions = getRequiredExtensions();
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();

    VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {};
    if (enableValidationLayers)
    {
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
        createInfo.ppEnabledLayerNames = validationLayers.data();

        populateDebugMessengerCreateInfo(debugCreateInfo);
        createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;
    }
    else
    {
        createInfo.enabledLayerCount = 0;
        createInfo.pNext = nullptr;
    }

    if (const VkResult result = vkCreateInstance(&createInfo, nullptr, &instance); result != VK_SUCCESS)
    {
        std::string reason;

        switch (result)
        {
        case -9:
            reason = "incompatible driver";
            break;
        default:
            reason = "unknown";
            break;
        }

        PLOGF << "Failed to create Vulkan instance: " << reason;
        throw std::runtime_error("Failed to create Vulkan instance: " + reason);
    }

    PLOGI << "Vulkan instance created.";
}

void CVKDeviceManager::setupDebugMessenger()
{
    if (!enableValidationLayers) return;

    VkDebugUtilsMessengerCreateInfoEXT createInfo;
    populateDebugMessengerCreateInfo(createInfo);

    if (CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create debug messenger!");
    }

    PLOGI << "Created debug messenger.";
}

void CVKDeviceManager::createSurface(){ m_window.createWindowSurface(instance, &surface_); }

void CVKDeviceManager::findDevices()
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

    if (deviceCount == 0)
    {
        throw std::runtime_error("Failed to find Vulkan compatible GPUs! Check your GPU manufacture's website to get the latest drivers.");
    }

    PLOGI << "Found " << deviceCount << " compatible GPU(s).";

    if (logDevice)
    {
        std::cout << "Device count: " << deviceCount << '\n';
    }

    std::vector<VkPhysicalDevice> physicalDevices(deviceCount);
    devices.reserve(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, physicalDevices.data());

    int index = 0;
    for (const auto& physicalDevice : physicalDevices)
    {
        VkPhysicalDeviceProperties physicalDeviceProperties;
        vkGetPhysicalDeviceProperties(physicalDevice, &physicalDeviceProperties);

        try
        {
            auto currentDevice = std::make_shared<CVKDevice>(physicalDevice, surface_);

            if (currentDevice->isSuitable() && currentDevice != nullptr)
            {
                devices.push_back(currentDevice);
                PLOGI << "Added device[" << index << "]: " <<physicalDeviceProperties.deviceName;
                index++;
            }
        }
        catch (const std::exception& e)
        {
            PLOGD << "Skipping device: " << physicalDeviceProperties.deviceName;
        }
    }

    if (devices.empty())
    {
        PLOGF << "Failed to find a suitable Vulkan device.";
        throw std::runtime_error("Failed to find a suitable Vulkan device!");
    }
}

std::vector<const char*> CVKDeviceManager::getRequiredExtensions() const
{
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

    if (enableValidationLayers)
    {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }

    if constexpr (FLAGS != 0)
    {
        extensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        extensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
    }

    return extensions;
}

bool CVKDeviceManager::checkValidationLayerSupport() const
{
    uint32_t layerCount = 0;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

    for (const char* layerName : validationLayers)
    {
        bool layerFound = false;

        for (const auto& layerProperties : availableLayers)
        {
            if (strcmp(layerName, layerProperties.layerName) == 0)
            {
                layerFound = true;
                break;
            }
        }

        if (!layerFound)
        {
            return false;
        }
    }

    return true;
}

void CVKDeviceManager::populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo)
{
    createInfo = {};
    createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    createInfo.pfnUserCallback = debugCallback;
    createInfo.pUserData = nullptr;
}

CVKDeviceManager::~CVKDeviceManager()
{
    for (auto & device : devices)
    {
        device.reset();
    }

    if (enableValidationLayers)
    {
        DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
    }

    vkDestroySurfaceKHR(instance, surface_, nullptr);
    vkDestroyInstance(instance, nullptr);

    PLOGI << "BVK device manager released.";
}

std::shared_ptr<CVKDevice> CVKDeviceManager::getDevicePtr()
{
    if (static_cast<size_t>(currentDeviceIndex) >= devices.size() || !devices[currentDeviceIndex])
    {
        PLOGF << "Failed to get device pointer.";
		throw std::runtime_error("Failed to get device pointer!");
    }

    if (!devices.at(currentDeviceIndex)->deviceInitialized())
    {
        devices.at(currentDeviceIndex)->init();
        PLOGI << "Initialized device[" << currentDeviceIndex << "]";
    }

    return devices[currentDeviceIndex];
}

std::vector<std::shared_ptr<CVKDevice>>* CVKDeviceManager::getDeviceList()
{
    return &devices;
}

bool CVKDeviceManager::switchDevice(int index)
{
    if (const size_t maxDeviceIndex = devices.size(); index > maxDeviceIndex || index < 0)
    {
        return false;
    }

    currentDeviceIndex = index;
    return true;
}

