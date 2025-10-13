// Import stardard C++ package
#include <chrono>
#include <cstdlib>
#include <memory>

// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/set_bool.hpp"

using namespace std::chrono_literals;

class SetBoolClient: public rclcpp::Node
{
    public:
        SetBoolClient():
        Node("set_bool_client")
        {
            // Convert node into a client that matches service's type and name
            set_bool_client_ = this->create_client<std_srvs::srv::SetBool>("/set_bool");
            
            // Check if service is available
            while (!set_bool_client_->wait_for_service(1s)){
                std::cout << "Service not available. Waiting for it" << std::endl;
            }

            std::cout << "Initializing client" << std::endl;
        }

        // Define protoccol for sending request
        std::shared_ptr<std_srvs::srv::SetBool::Response> send_request(bool data_){
            // Declare and initialize client's request
            auto request_msg_ = std::make_shared<std_srvs::srv::SetBool::Request>();
            request_msg_->data = data_;

            // Create a future possible response using an asynchronous call,
            // with no risk of blocking other ROS and non-ROS processes
            auto response_future = set_bool_client_->async_send_request(request_msg_);
            
            // Wait until asynchronous call delivers result
            auto request_status = rclcpp::spin_until_future_complete(
                this->get_node_base_interface(), 
                response_future
            );

            if (request_status == rclcpp::FutureReturnCode::SUCCESS){
                auto response_msg = response_future.get();
                return response_msg;
            }
        }
    private:
        // Define client
        rclcpp::Client<std_srvs::srv::SetBool>::SharedPtr set_bool_client_;         
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    bool data = true;
    
    auto client_node = std::make_shared<SetBoolClient>();
    std::cout << std::boolalpha;
    std::cout << "Request's data: " << data << std::endl;
    
    auto response_msg = client_node->send_request(data);
    std::cout << std::boolalpha;
    std::cout << "Response's success: " << response_msg->success << std::endl;
    std::cout << "Response's message: " << response_msg->message << std::endl;
    rclcpp::shutdown();
    return 0;
}