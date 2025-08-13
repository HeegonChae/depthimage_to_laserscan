#include <functional>
#include <stdexcept>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>

#include <depthimage_to_laserscan/ros_communicator.hpp>

namespace depthimage_to_laserscan
{

DepthImageToLaserScanROS::DepthImageToLaserScanROS(const rclcpp::NodeOptions & options)
: rclcpp::Node("depthimage_to_laserscan", options)
{
  auto qos = rclcpp::SystemDefaultsQoS();
  cam_info_sub_ = this->create_subscription<sensor_msgs::msg::CameraInfo>(
    "depth_camera_info", qos,
    std::bind(
      &DepthImageToLaserScanROS::infoCb, this,
      std::placeholders::_1));

  depth_image_sub_ =
    this->create_subscription<sensor_msgs::msg::Image>(
    "depth", qos,
    std::bind(&DepthImageToLaserScanROS::depthCb, this, std::placeholders::_1));

  scan_pub_ = this->create_publisher<sensor_msgs::msg::LaserScan>("scan", qos);

  float scan_time = this->declare_parameter("scan_time", 0.033);

  float range_min = this->declare_parameter("range_min", 0.45);
  float range_max = this->declare_parameter("range_max", 10.0);

  int scan_height = this->declare_parameter("scan_height", 1);

  std::string output_frame = this->declare_parameter("output_frame", "camera_depth_frame");

  dtl_ = std::make_unique<depthimage_to_laserscan::DepthImageToLaserScan>(
    scan_time, range_min, range_max, scan_height, output_frame);
}

DepthImageToLaserScanROS::~DepthImageToLaserScanROS()
{
}

void DepthImageToLaserScanROS::infoCb(sensor_msgs::msg::CameraInfo::SharedPtr info)
{
  cam_info_ = info;
}

void DepthImageToLaserScanROS::depthCb(const sensor_msgs::msg::Image::SharedPtr image)
{
  if (nullptr == cam_info_) {
    RCLCPP_INFO(get_logger(), "No camera info, skipping point cloud squash");
    return;
  }

  try {
    sensor_msgs::msg::LaserScan::UniquePtr scan_msg = dtl_->convert_msg(image, cam_info_);
    scan_pub_->publish(std::move(scan_msg));
  } catch (const std::runtime_error & e) {
    RCLCPP_ERROR(get_logger(), "Could not convert depth image to laserscan: %s", e.what());
  }
}
}  // namespace depthimage_to_laserscan

RCLCPP_COMPONENTS_REGISTER_NODE(depthimage_to_laserscan::DepthImageToLaserScanROS)
