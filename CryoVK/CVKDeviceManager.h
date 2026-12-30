#ifndef BVKDEVICEMANAGER_H
#define BVKDEVICEMANAGER_H

// STD
#include <memory>
#include <mutex>
#include <iostream>
#include <vector>
#include <cstring>

// Vulkan
#include <vulkan/vulkan.h>

// GLFW
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// Plog
#include <plog/Log.h>

// CryoVK
#include "CVKDevice.h"
#include "CVKWindow.h"

#ifndef FLAGS
#ifdef APPLE
#define FLAGS VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR
#else
#define FLAGS 0
#endif // APPLE
#endif // FLAGS

/// @brief Manages a list of all available vulkan ready devices suitable for the application.
class CVKDeviceManager
{
public:

#ifdef DEBUG
    bool enableValidationLayers = true;
#else
    bool enableValidationLayers = false;
#endif

    explicit CVKDeviceManager(CVKWindow &window);

    CVKDeviceManager(const CVKDeviceManager&) = delete;
    CVKDeviceManager& operator=(const CVKDeviceManager&) = delete;
    CVKDeviceManager(CVKDeviceManager&&) = delete;
    CVKDeviceManager& operator=(CVKDeviceManager&&) = delete;

    ~CVKDeviceManager();

    /// @brief Returns the Vulkan instance.
    [[nodiscard]] VkInstance getVkInstance() const { return instance; };
    /// @brief Returns a pointer to the current selected device. Default: 0
    std::shared_ptr<CVKDevice> getDevicePtr();
    /// @brief  Returns a pointer to the list of CVKDevice objects created by the manager for each found GPU.
    std::vector<std::shared_ptr<CVKDevice>>* getDeviceList();

    bool switchDevice(int index);

private:

#ifdef DEBUG
    const bool logDevice = true;
#else
    const bool logDevice = false;
#endif

    VkInstance instance{};
    VkDebugUtilsMessengerEXT debugMessenger{};

    CVKWindow &m_window;

    VkSurfaceKHR surface_ = VK_NULL_HANDLE;

    const std::vector<const char*> validationLayers = { "VK_LAYER_KHRONOS_validation" };

    std::vector<std::shared_ptr<CVKDevice>> devices;
    int currentDeviceIndex = 0; /// @brief Index of current device in device list.

    void createInstance();
    void setupDebugMessenger();
    void createSurface();
    void findDevices();

    [[nodiscard]] std::vector<const char*> getRequiredExtensions() const;
    [[nodiscard]] bool checkValidationLayerSupport() const;

    static void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
};


#endif // BVKDEVICEMANAGER_H
