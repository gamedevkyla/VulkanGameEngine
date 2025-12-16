# Basic CMAKE setup
cmake_minimum_required(VERSION 4.0.0)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/CMake")

# Configuration
project(LearnVulkanAPICourse VERSION 1.0.0 LANGUAGES C CXX)
set(CXX_STANDARD 23)

add_subdirectory(Engine)
add_subdirectory(Window-Instances-Devices)