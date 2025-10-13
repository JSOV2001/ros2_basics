#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_srvs.srv import SetBool
import time

class SetBoolClient(Node):
    def __init__(self):
        super().__init__("set_bool_client")
        
        # Convert node into a client that matches service's type and name
        self.client = self.create_client(SetBool, "/set_bool")

        # Initialize client's request
        self.request_msg_ = SetBool.Request()
        
        # Check if service is available 
        while not self.client.wait_for_service(5):
            print("Service not available. Waiting for it")
            time.sleep(1.0)
        print("Initializing service client")

    # Define protoccol for sending request
    def send_request(self, data):
        # Initialize client's request
        self.request_msg_.data = data
        
        # Create a future possible response using an asynchronous call,
        # with no risk of blocking other ROS and non-ROS processes
        response_future = self.client.call_async(self.request_msg_)

        # Wait until asynchronous call delivers result
        rclpy.spin_until_future_complete(self, response_future)
        response_msg = response_future.result()

        return response_msg

def main():
    rclpy.init()
    client_node = SetBoolClient()
    data = True
    try:
        print(f"Request's data: {data}") 
        response_msg = client_node.send_request(data)
        print(f"Response's success: {response_msg.success}")
        print(f"Response's message: {response_msg.message}")
    except KeyboardInterrupt:
        client_node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()