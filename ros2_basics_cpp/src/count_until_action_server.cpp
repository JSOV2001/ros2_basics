// Import stardard C++ package
#include <functional>
#include <memory>
#include <thread>

// Import ROS2 C++ package
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_components/register_node_macro.hpp"
#include "ros2_basics_interfaces/action/count_until.hpp"

namespace ros2_basics{
    class CountUntilActionServer : public rclcpp::Node {
        public:
            using CountUntil = ros2_basics_interfaces::action::CountUntil;
            using GoalHandleCountUntil = rclcpp_action::ServerGoalHandle<CountUntil>;

            explicit CountUntilActionServer(const rclcpp::NodeOptions & options = rclcpp::NodeOptions()):
            Node("count_until_action_server", options)
            {
                // Convert node into a server with a specific type and name
                using namespace std::placeholders;

                this->action_server_ = rclcpp_action::create_server<CountUntil>(
                    this,
                    "/count_until",
                    std::bind(&CountUntilActionServer::handle_goal, this, _1, _2),
                    std::bind(&CountUntilActionServer::handle_cancel, this, _1),
                    std::bind(&CountUntilActionServer::handle_accepted, this, _1)
                );

                RCLCPP_INFO(this->get_logger(), "Initializing action server");
            }
        private:
            rclcpp_action::Server<CountUntil>::SharedPtr action_server_;

            // Define protoccol for handling goals
            rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const CountUntil::Goal> goal){
                RCLCPP_INFO(this->get_logger(), "Processing input:");
                RCLCPP_INFO(this->get_logger(),"\tTarget: %li", goal->target_number);
                RCLCPP_INFO(this->get_logger(),"\tPeriod: %.2f", goal->period);
                (void)uuid;
                return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
            }

            // Define protoccol for handling cancellation
            rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandleCountUntil> goal_handle){
                RCLCPP_INFO(
                    this->get_logger(),
                    "Received request to cancel goal"
                );
                (void)goal_handle;
                return rclcpp_action::CancelResponse::ACCEPT;
            }

            // Define protoccol for handling goal accept
            void handle_accepted(const std::shared_ptr<GoalHandleCountUntil> goal_handle){
                using namespace std::placeholders;

                // this needs to return quickly to avoid blocking the executor,
                // so spin up a new thread
                std::thread{
                    std::bind(&CountUntilActionServer::execute_goal, this, _1),
                    goal_handle
                }.detach();
            }

            // Define protoccol for executing goal, as well as getting result and feedback
            void execute_goal(const std::shared_ptr<GoalHandleCountUntil> goal_handle){
                RCLCPP_INFO(this->get_logger(),"Executing goal:");
                
                // Get goal
                const auto goal = goal_handle->get_goal();
                int target_number = goal->target_number;
                float period = goal->period;
                float frequency = 1.0 / period;
                
                // Declare feedback
                auto feedback = std::make_shared<CountUntil::Feedback>();

                // Declare result
                auto result = std::make_shared<CountUntil::Result>();

                int counter = 0;
                rclcpp::Rate loop_rate(frequency);
                for (int i = 0; (i < target_number) && rclcpp::ok(); ++i) {
                    // Check if there is a cancel request
                    if (goal_handle->is_canceling()) {
                        result->reached_number = counter;
                        goal_handle->canceled(result);
                        RCLCPP_INFO(this->get_logger(), "Goal canceled");
                        return;
                    }

                    loop_rate.sleep();
                    counter++;
                    
                    // Publish feedback meanwhile
                    feedback->current_number = counter;
                    goal_handle->publish_feedback(feedback);
                    RCLCPP_INFO(this->get_logger(), "\tCurrent Number: %li", counter);
                }
                
                // As the goal processing is done,
                // send goal's status to the client
                if (rclcpp::ok()) {
                    // Initialize and send result
                    result->reached_number = counter;
                    goal_handle->succeed(result);
                    RCLCPP_INFO(this->get_logger(), "Goal succeeded\n");
                }
            }
    };
}

RCLCPP_COMPONENTS_REGISTER_NODE(ros2_basics::CountUntilActionServer)