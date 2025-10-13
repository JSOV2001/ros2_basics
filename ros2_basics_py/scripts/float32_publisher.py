#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import Float32

class Float32Publisher(Node):
    def __init__(self):
        super().__init__("float32_publisher")
        
        # Convert node into a publisher with a specific type and name
        self.float32_pub_ = self.create_publisher(Float32, "/float32", 10)

        # Initialize a message
        self.float32_msg_ = Float32()
        self.float32_msg_.data = 0.0

        # Publish message periodically
        self.float32_timer_ = self.create_timer(1.0, self.publish_msg)
        
        print("Initializing publisher")
    
    # Define protoccol for sending message
    def publish_msg(self):
        self.float32_msg_.data += 0.1
        self.float32_pub_.publish(self.float32_msg_)

def main():
    rclpy.init()
    publisher_node = Float32Publisher()
    try:
        rclpy.spin(publisher_node)
    except KeyboardInterrupt:
        publisher_node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()