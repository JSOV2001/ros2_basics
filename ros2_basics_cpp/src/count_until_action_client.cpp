// Import stardard C++ package
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <sstream>

// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "ros2_basics_interfaces/action/count_until.hpp"

namespace ros2_basics{
    class CountUntilActionClient : public rclcpp::Node{
        public:
            using CountUntil = ros2_basics_interfaces::action::CountUntil;
            using GoalHandleCountUntil = rclcpp_action::ClientGoalHandle<CountUntil>;

            explicit CountUntilActionClient(const rclcpp::NodeOptions & options)
            : Node("count_until_action_client", options)
            {
                this->count_until_client_ = rclcpp_action::create_client<CountUntil>(
                    this,
                    "/count_until"
                );

                this->timer_ = this->create_wall_timer(
                    std::chrono::milliseconds(500),
                    std::bind(&CountUntilActionClient::send_goal, this)
                );
            }

            void send_goal(){
                using namespace std::placeholders;
                this->timer_->cancel();
                if (!this->count_until_client_->wait_for_action_server()){
                    RCLCPP_ERROR(
                        this->get_logger(),
                        "Action server not available after waiting"
                    );
                    rclcpp::shutdown();
                }

                auto goal_msg = CountUntil::Goal();
                goal_msg.target_number = 20;
                goal_msg.period = 0.5;

                RCLCPP_INFO(
                    this->get_logger(), 
                    "Go up to %i every %.2f seconds",
                    goal_msg.target_number,
                    goal_msg.period
                );

                auto send_goal_options = rclcpp_action::Client<CountUntil>::SendGoalOptions();

                // Add a callback function for getting goal status
                send_goal_options.goal_response_callback = std::bind(&CountUntilActionClient::goal_response_callback, this, _1);
                
                // Add a callback function for getting feedback
                send_goal_options.feedback_callback = std::bind(&CountUntilActionClient::feedback_callback, this, _1, _2);
                
                // Add a callback function for getting result
                send_goal_options.result_callback = std::bind(&CountUntilActionClient::result_callback, this, _1);
                
                // Create a future possible response using an asynchronous call,
                // with no risk of blocking other ROS and non-ROS processes
                this->count_until_client_->async_send_goal(goal_msg, send_goal_options);
            }

        private:
            rclcpp_action::Client<CountUntil>::SharedPtr count_until_client_;
            rclcpp::TimerBase::SharedPtr timer_;

            // Define protoccol for getting the goal status from the server
            void goal_response_callback(const GoalHandleCountUntil::SharedPtr& goal_handle){
                if (!goal_handle){
                    RCLCPP_ERROR(
                        this->get_logger(),
                        "Goal was rejected by server"
                    );
                }
                else{
                    RCLCPP_INFO(
                        this->get_logger(),
                        "Goal was accepted by server"
                    );
                }
            }

            
            // Define protoccol for getting the result from the server
            void feedback_callback(GoalHandleCountUntil::SharedPtr, const std::shared_ptr<const CountUntil::Feedback> feedback){
                RCLCPP_INFO(
                    this->get_logger(),
                    "\tCurrent Number: %li", feedback->current_number
                );
            }

            // Define protoccol for getting feedback from the server
            void result_callback(const GoalHandleCountUntil::WrappedResult& result){
                switch (result.code) {
                    case rclcpp_action::ResultCode::SUCCEEDED:
                        break;
                    case rclcpp_action::ResultCode::ABORTED:
                        RCLCPP_ERROR(this->get_logger(), "Goal was aborted");
                        return;
                    case rclcpp_action::ResultCode::CANCELED:
                        RCLCPP_ERROR(this->get_logger(), "Goal was canceled");
                        return;
                    default:
                        RCLCPP_ERROR(this->get_logger(), "Unknown result code");
                        return;
                }

                RCLCPP_INFO(this->get_logger(), "Result: %li", result.result->reached_number);
                rclcpp::shutdown();
            }
    };
}

RCLCPP_COMPONENTS_REGISTER_NODE(ros2_basics::CountUntilActionClient)