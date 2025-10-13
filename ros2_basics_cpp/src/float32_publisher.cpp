// Import stardard C++ package
#include <chrono>
#include <functional>
#include <memory>
#include <string>
// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32.hpp"

using namespace std::chrono_literals;

class Float32Publisher : public rclcpp::Node{
    public:
      Float32Publisher():
      Node("float32_publisher")
      {
        // Convert node into a publisher with a specific type and name
        float32_pub_ = this->create_publisher<std_msgs::msg::Float32>("/float32", 10);
        
        // Publish message periodically
        float32_timer_ = this->create_wall_timer(
          500ms, 
          std::bind(&Float32Publisher::publish_msg, this)
        );

        // Initialize message
        float32_msg_.data = 0.0;

        std::cout << "Initializing publisher" << std::endl;
      }

  private:
    // Define protoccol for sending message
    void publish_msg()
    {
      float32_msg_.data += 0.1;
      float32_pub_->publish(float32_msg_);
    }
    
    // Declare publisher
    rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr float32_pub_;

    // Declare periodical timer
    rclcpp::TimerBase::SharedPtr float32_timer_;

    // Declare message
    std_msgs::msg::Float32 float32_msg_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto publisher_node = std::make_shared<Float32Publisher>();
  rclcpp::spin(publisher_node);
  rclcpp::shutdown();
  return 0;
}