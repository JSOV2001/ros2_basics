cmake_minimum_required(VERSION 3.8)
project(ros2_basics_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
find_package(rosidl_default_generators REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(ros2_basics_interfaces REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rclcpp_components REQUIRED)

# Create and install C++ executables
add_executable(basic src/basic_node.cpp)
ament_target_dependencies(basic rclcpp)

add_executable(float32_publisher src/float32_publisher.cpp)
ament_target_dependencies(float32_publisher rclcpp std_msgs)

add_executable(float32_subscriber src/float32_subscriber.cpp)
ament_target_dependencies(float32_subscriber rclcpp std_msgs)

add_executable(set_bool_server src/set_bool_server.cpp)
ament_target_dependencies(set_bool_server rclcpp std_srvs)

add_executable(set_bool_client src/set_bool_client.cpp)
ament_target_dependencies(set_bool_client rclcpp std_srvs)

install(TARGETS
  basic
  float32_publisher
  float32_subscriber
  set_bool_server
  set_bool_client
  DESTINATION lib/${PROJECT_NAME}
)

# Compile action server
add_library(action_server SHARED src/count_until_action_server.cpp)

target_include_directories(action_server PRIVATE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_compile_definitions(action_server PRIVATE
  "ROS2_BASICS_BUILDING_DLL"
)

ament_target_dependencies(action_server
  "ros2_basics_interfaces"
  "rclcpp"
  "rclcpp_action"
  "rclcpp_components"
)

rclcpp_components_register_node(action_server PLUGIN "ros2_basics::CountUntilActionServer" EXECUTABLE count_until_action_server)

install(TARGETS
  action_server
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# Compile action client
add_library(action_client SHARED src/count_until_action_client.cpp)

target_include_directories(action_client PRIVATE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

target_compile_definitions(action_client
  PRIVATE "ROS2_BASICS_BUILDING_DLL")

ament_target_dependencies(action_client
  "ros2_basics_interfaces"
  "rclcpp"
  "rclcpp_action"
  "rclcpp_components"
)

rclcpp_components_register_node(action_client PLUGIN "ros2_basics::CountUntilActionClient" EXECUTABLE count_until_action_client)

install(TARGETS
  action_client
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
