# CMakeList.txt: Vulkan3DEngine에 대한 CMake 프로젝트, 여기에 소스를 포함하고
# 프로젝트 특정 논리를 정의합니다.
#
set(CMAKE_CXX_STANDARD 20)

# 이 프로젝트의 실행 파일에 소스를 추가합니다.
add_executable (Vulkan3DEngine "Vulkan3DEngine.cpp" "Vulkan3DEngine.h" "VulkanMain/VulkanDebug/VulkanDebug.h" "VulkanMain/VulkanDebug/VulkanDebug.cpp" "VulkanMain/Main/Main.cpp" "VulkanMain/Main/Main.h" "VulkanMain/Vertex/Vertex.h" "VulkanMain/Vertex/Vertex.cpp" "VulkanMain/Utils/Utils.cpp" "VulkanMain/Utils/Utils.h" "VulkanMain/Main/Main2.cpp" "VulkanMain/Vertex/UBO/Ubo.h"  "VulkanMain/Main/Load3D/Load3D.cpp" "VulkanMain/Main/Load3D/Load3D.h" "VulkanMain/Main/Load3D/ModelLoader.h" "VulkanMain/Main/Load3D/TinyGltf.cpp" "VulkanMain/EngineAPI/EngineAPI.h" "VulkanMain/EngineAPI/EngineAPI.cpp")

target_include_directories(Vulkan3DEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(Vulkan3DEngine PRIVATE
	"C:/VulkanSDK/1.4.328.1/Include"
	"C:/Users/kym10/Desktop/PhysX-4.0.0/physx/include"
	"C:/Users/kym10/Desktop/glm-1.0.2"
	"C:/Users/kym10/Desktop/glfw-3.4.bin.WIN64/include"
	"C:/Users/kym10/Desktop/tinygltf-2.9.7/tinygltf-2.9.7"
)

target_link_directories(Vulkan3DEngine PRIVATE
	"C:/VulkanSDK/1.4.328.1/Lib"
	"C:/Users/kym10/Desktop/PhysX-4.0.0/physx/bin/win.x86_64.vc141.mt"
	"C:/Users/kym10/Desktop/glfw-3.4.bin.WIN64/lib-vc2022"
)

target_link_libraries(Vulkan3DEngine PRIVATE
	"C:/VulkanSDK/1.4.328.1/Lib/vulkan-1.lib"
	"C:/Users/kym10/Desktop/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.lib"
)

message(STATUS "---- ENGINE SOURCES ----")
foreach(src ${ENGINE_SOURCES})
    message(STATUS ${src})
endforeach()

target_compile_definitions(Vulkan3DEngine PRIVATE PX_PHYSX_STATIC_LIB)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Vulkan3DEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: 필요한 경우 테스트를 추가하고 대상을 설치합니다.
