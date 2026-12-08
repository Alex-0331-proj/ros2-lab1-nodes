cmake_minimum_required(VERSION 3.8)
project(lab1_nodes)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)

add_library(status_component SHARED src/status_component.cpp)
target_compile_features(status_component PUBLIC cxx_std_17)
ament_target_dependencies(status_component rclcpp rclcpp_components)
rclcpp_components_register_nodes(status_component "lab1_nodes::StatusComponent")

add_executable(lifecycle_pair src/lifecycle_pair.cpp)
target_compile_features(lifecycle_pair PUBLIC cxx_std_17)
ament_target_dependencies(lifecycle_pair rclcpp rclcpp_lifecycle)

install(TARGETS status_component lifecycle_pair
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME})

ament_package()
