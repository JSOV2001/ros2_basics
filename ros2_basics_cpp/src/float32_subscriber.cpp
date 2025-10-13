// Import stardard C++ package
#include <chrono>
#include <functional>
#include <memory>
#include <string>
// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

using std::placeholders::_1;

class Float32Subscriber : public rclcpp::Node
{
  public:
    Float32Subscriber()
    : Node("float32_subscriber")
    {
      // Convert node into a subscriber that matches a publisher's type and name
      float32_sub_ = this->create_subscription<std_msgs::msg::Float32>(
        "/float32",
        10,
        std::bind(&Float32Subscriber::listen_msg, this, _1)
      );
    }
  
  private:
    // Define protoccol for receiving message
    void listen_msg(const std_msgs::msg::Float32::SharedPtr float32_msg) const{
      RCLCPP_INFO(this->get_logger(), "Data: '%0.2f'", float32_msg->data);
    }

    // Declare subscriber
    rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr float32_sub_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto subscriber_node = std::make_shared<Float32Subscriber>();
  rclcpp::spin(subscriber_node);
  rclcpp::shutdown();
  return 0;
}