find_package(glfw3 REQUIRED)
find_package(Vulkan REQUIRED)

add_library(CryoDX
        CDXWindow.cpp
        CDXWindow.h
        stdafx.h
        stdafx.cpp
        CDXApp.cpp
        CDXApp.h
        CDXPipeline.cpp
        CDXPipeline.h
        CDXHelper.h
        CDXMinGWFix.h
)

target_include_directories(CryoDX PRIVATE ../include)
target_link_libraries(CryoDX PRIVATE user32 gdi32 kernel32 glfw Vulkan::Vulkan d3d12 dxgi dxguid d3dcompiler CryoCore plog::plog)