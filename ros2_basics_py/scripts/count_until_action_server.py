#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer
from ros2_basics_interfaces.action import CountUntil
from rclpy.action.server import ServerGoalHandle
import time

class CountUntilServer(Node):
    def __init__(self):
        super().__init__('count_until_server')
        
        # Convert node into a server with a specific type and name
        self.count_until_server = ActionServer(
            self,
            CountUntil,
            "/count_until",
            self.execute_goal
        )
        print("Initializing action server")
    
    # Define protoccol for executing goal,
    # and getting result and feedback
    def execute_goal(self, goal_handle: ServerGoalHandle):
        # Get goal
        target_number = goal_handle.request.target_number
        period = goal_handle.request.period

        # Declare feedback
        feedback_msg = CountUntil.Feedback()

        # Declare result
        result_msg = CountUntil.Result()
        
        # Process goal
        counter = 0
        print(f"Executing goal:")
        for i in range(target_number):
            counter += 1
            # Publish feedback meanwhile
            feedback_msg.current_number = counter
            goal_handle.publish_feedback(feedback_msg)
            print(f"Current Number #{i}: {counter}")
            time.sleep(period)
        
        # As the goal processing is done
        # Send goal's status to the client
        goal_handle.succeed()

        # Initialize and return result
        result_msg.reached_number = counter
        print("Goal succeeded")
        return result_msg

def main():
    rclpy.init()
    count_until_server_node = CountUntilServer()
    try:
        rclpy.spin(count_until_server_node)
    except KeyboardInterrupt:
        count_until_server_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
