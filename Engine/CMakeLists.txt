# Setup dependecies
find_package(Vulkan REQUIRED)
include(GLFW)
include(Spdlog)
include(GLM)

if(APPLE)
    include(MoltenVK)
endif()

add_library(EngineObj OBJECT)

target_link_libraries(EngineObj PUBLIC Vulkan::Vulkan glfw spdlog::spdlog glm::glm)
target_include_directories(EngineObj PUBLIC Vulkan::Headers "${GLFW_SOURCE_DIR}/deps" "${CMAKE_SOURCE_DIR}")

add_library(Engine STATIC)
target_link_libraries(Engine PUBLIC EngineObj)

add_subdirectory(Core)