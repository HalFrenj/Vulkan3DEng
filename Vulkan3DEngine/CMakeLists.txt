# CMakeList.txt: Vulkan3DEngine에 대한 CMake 프로젝트, 여기에 소스를 포함하고
# 프로젝트 특정 논리를 정의합니다.
#
set(CMAKE_CXX_STANDARD 20)
include(FetchContent)

# 1. GLM (헤더 전용 수학 라이브러리)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG       1.0.1
)

# 2. GLFW (창 생성 및 입력 라이브러리)
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_INSTALL OFF CACHE INTERNAL "")
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)

# 3. TinyGLTF (GLTF 로더)
FetchContent_Declare(
    tinygltf
    GIT_REPOSITORY https://github.com/syoyo/tinygltf.git
    GIT_TAG        v2.9.7
)

# 한꺼번에 가져오기 (이름은 위에서 정한 것과 일치해야 함)
FetchContent_MakeAvailable(glm glfw tinygltf)

# 이 프로젝트의 실행 파일에 소스를 추가합니다.
add_executable (Vulkan3DEngine 
	"Vulkan3DEngine.cpp" 
	"Vulkan3DEngine.h" 
	"VulkanMain/VulkanDebug/VulkanDebug.h" 
	"VulkanMain/VulkanDebug/VulkanDebug.cpp" 
	"VulkanMain/Main/Main.cpp" 
	"VulkanMain/Main/Main.h" 
	"VulkanMain/Vertex/Vertex.h" 
	"VulkanMain/Vertex/Vertex.cpp" 
	"VulkanMain/Utils/Utils.cpp" 
	"VulkanMain/Utils/Utils.h" 
	"VulkanMain/Main/Main2.cpp" 
	"VulkanMain/Vertex/UBO/Ubo.h"  
	"VulkanMain/Main/Load3D/Load3D.cpp"
	"VulkanMain/Main/Load3D/Load3D.h" 
	"VulkanMain/Main/Load3D/ModelLoader.h" 
	"VulkanMain/Main/Load3D/TinyGltf.cpp" 
	"VulkanMain/EngineAPI/EngineAPI.h"
	"VulkanMain/EngineAPI/EngineAPI.cpp" 
 "VulkanMain/EngineAPI/RenderAPI/EngineAPIRender.h" "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignals.h" "VulkanMain/EngineAPI/RenderAPI/EngineAPIRender.cpp" "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignalQueue.h" "VulkanMain/EngineAPI/RenderAPI/SPSCQueue.h" "VulkanMain/EngineAPI/RenderAPI/BackEnd/RenderSignalQueue.cpp" "VulkanMain/EngineAPI/RenderAPI/BackEnd/BackEndRender.cpp" "VulkanMain/EngineAPI/RenderAPI/BackEnd/BackEndRender.h" "VulkanMain/EngineAPI/RenderAPI/RenderWorld/RenderWorld.h" "VulkanMain/EngineAPI/RenderAPI/RenderWorld/RenderWorld.cpp")

target_include_directories(Vulkan3DEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# --- 2. Vulkan 찾기 (시스템 설치본 활용) ---
find_package(Vulkan REQUIRED)

# --- 4. 경로 설정 자동화 (핵심) ---
# 더 이상 "C:/..." 경로를 직접 입력할 필요가 없습니다.
target_link_libraries(Vulkan3DEngine PRIVATE
    Vulkan::Vulkan          # Vulkan SDK 경로 자동 연결
    glfw                    # FetchContent가 만든 타겟
    glm::glm                # FetchContent가 만든 타겟
    tinygltf                # FetchContent가 만든 타겟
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
