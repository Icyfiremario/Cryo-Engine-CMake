find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

add_library(CryoVK
        CVKWindow.cpp
        CVKWindow.h
        CVKApp.cpp
        CVKApp.h
        CVKDeviceManager.cpp
        CVKDeviceManager.h
        CVKDevice.cpp
        CVKDevice.h
        CVKSwapChain.cpp
        CVKSwapChain.h
        CVKRenderSystemManager.cpp
        CVKRenderSystemManager.h
        CVKRenderer.cpp
        CVKRenderer.h
        CVKRenderSystem.cpp
        CVKRenderSystem.h
        CVKPipeline.cpp
        CVKPipeline.h
        CVKModel.cpp
        CVKModel.h
        CVKBuffer.cpp
        CVKBuffer.h
        CVKFrameInfo.h
        CVKObject.cpp
        CVKObject.h
        CVKDescriptors.cpp
        CVKDescriptors.h
)

target_include_directories(CryoVK PRIVATE ../include)
target_link_libraries(CryoVK PRIVATE glfw Vulkan::Vulkan CryoCore plog::plog)