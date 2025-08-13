#include <depthimage_to_laserscan/ros_communicator.hpp>

#include <rclcpp/rclcpp.hpp>

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  auto node = std::make_shared<depthimage_to_laserscan::DepthImageToLaserScanROS>(
    rclcpp::NodeOptions());

  rclcpp::spin(node);

  rclcpp::shutdown();

  return 0;
}
