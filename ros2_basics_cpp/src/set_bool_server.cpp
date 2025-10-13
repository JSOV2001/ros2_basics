// Import stardard C++ package
#include <chrono>
#include <functional>
#include <memory>
#include <string>

// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/set_bool.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;
using std::placeholders::_2;

class SetBoolServer: public rclcpp::Node
{
    public:
        SetBoolServer(): Node("set_bool_server")
        {
            // Convert node into a server with a specific type and name
            set_bool_server_ = this->create_service<std_srvs::srv::SetBool>(
                "/set_bool",
                 std::bind(&SetBoolServer::execute_request, this, _1, _2)
            );
            std::cout << "Initializing server" << std::endl;
        }
    private:
        // Define protoccol for receiving request
        void execute_request (const std::shared_ptr<std_srvs::srv::SetBool::Request> request_msg, std::shared_ptr<std_srvs::srv::SetBool::Response> response_msg){
            bool data = request_msg->data;
            std::cout << std::boolalpha;
            std::cout << "Processing input: " << data << std::endl;

            if (data == true){
                response_msg->success = true;
                response_msg->message = "Success achieved!";
            }
            else{
                response_msg->success = false;
                response_msg->message = "Success not achieved!";
            }
        }

        // Initialize server
        rclcpp::Service<std_srvs::srv::SetBool>::SharedPtr set_bool_server_;
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SetBoolServer>());
    rclcpp::shutdown();
    return 0;
}