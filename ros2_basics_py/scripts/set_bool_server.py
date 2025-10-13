#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_srvs.srv import SetBool

class SetBoolServer(Node):
    def __init__(self):
        super().__init__("set_bool_server")
        
        # Convert node into a server with a specific type and name
        self.set_bool_server_ = self.create_service(SetBool, "/set_bool", self.execute_request)
        print("Initializing service server")
    
    # Define protoccol for receiving request
    def execute_request(self, request_msg, response_msg):
        data = request_msg.data
        print(f"Processing input: {data}")

        if data:
            response_msg.success = True
            response_msg.message = "Success achieved!"
        else:
            response_msg.success = False
            response_msg.message = "Success not achieved!"
        return response_msg

def main():
    rclpy.init()
    server_node = SetBoolServer()
    try:
        rclpy.spin(server_node)
    except KeyboardInterrupt:
        server_node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()