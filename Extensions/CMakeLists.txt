cmake_minimum_required(VERSION 3.10)
project(VulkanExtChecker)

# Locate Vulkan SDK
find_package(Vulkan REQUIRED)

message ("Vulkan_INCLUDE_DIRS: ${Vulkan_INCLUDE_DIRS}")
message ("Vulkan_LIBRARIES:    ${Vulkan_LIBRARIES}")

file (GLOB VULKAN_CHECKER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file (GLOB VULKAN_CHECKER_INC "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")

add_executable(
  ${PROJECT_NAME}
  ${VULKAN_CHECKER_SRC}
  ${VULKAN_CHECKER_INC}
)

# If CMake supports imported targets use this:
target_link_libraries(
  ${PROJECT_NAME} PRIVATE 
  Vulkan::Vulkan
)
