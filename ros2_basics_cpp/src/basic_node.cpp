// Import stardard C++ package
#include <chrono>
#include <functional>
#include <memory>
#include <string>
// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp" // ROS Client Library in C++

using namespace std::chrono_literals;

// Class with basic ROS2 functionalites
class Basic : public rclcpp::Node // ROS2 functionalities comes from inherintace
{
    public:
        // Assign a name to the node
        Basic(): Node("basic")
        {
        }

    private:
};

int main(int argc, char* argv[])
{
    // Initialize ROS2 communications
    rclcpp::init(argc, argv);
    
    // Declare node
    auto node = std::make_shared<Basic>();

    // Keep the node running indefinitively
    rclcpp::spin(node);

    // Destroy the node explicitly,
    // with no risk of left-over processes
    rclcpp::shutdown();
    return 0;
}