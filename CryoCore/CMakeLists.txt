find_package(glfw3 REQUIRED)
find_package(Vulkan REQUIRED)
find_package(OpenGL REQUIRED)
#find_package(GLEW REQUIRED)

add_library(CryoCore
        Common/CEWindow.cpp
        Common/CEWindow.h
        Common/CEModel.cpp
        Common/CEModel.h
        CEUtils.h
        Common/CEObject.cpp
        Common/CEObject.h
        Managers/CEAppManager.cpp
        Managers/CEAppManager.h
        Common/CEApp.cpp
        Common/CEApp.h
        Common/CECamera.cpp
        Common/CECamera.h
)

target_include_directories(CryoCore PRIVATE ../include)
target_link_libraries(CryoCore PRIVATE glfw Vulkan::Vulkan glad OpenGL::GL plog::plog Freezer::Freezer)

if (DIRECTX_AVAILABLE)
    target_link_libraries(CryoCore PRIVATE d3d12 dxgi d3dcompiler)
endif (DIRECTX_AVAILABLE)