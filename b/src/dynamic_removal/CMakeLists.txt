cmake_minimum_required(VERSION 3.8)
project(dynamic_removal)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找依赖
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(pcl_conversions REQUIRED)
find_package(std_msgs REQUIRED)

# 查找PCL
find_package(PCL REQUIRED COMPONENTS common io filters kdtree)

# 包含目录
include_directories(
  include
  ${PCL_INCLUDE_DIRS}
)

# 添加可执行文件
add_executable(dynamic_removal_node
  src/dynamic_removal.cpp
)

# 添加依赖
ament_target_dependencies(dynamic_removal_node
  rclcpp
  sensor_msgs
  pcl_conversions
  std_msgs
)

# 链接PCL库
target_link_libraries(dynamic_removal_node
  ${PCL_LIBRARIES}
)

# 安装目标
install(TARGETS
  dynamic_removal_node
  DESTINATION lib/${PROJECT_NAME}
)

# 导出依赖
ament_export_dependencies(rclcpp sensor_msgs pcl_conversions std_msgs)

ament_package()