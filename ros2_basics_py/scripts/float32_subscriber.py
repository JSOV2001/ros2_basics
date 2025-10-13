#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import Float32

class Float32Subscriber(Node):
    def __init__(self):
        super().__init__("float32_subscriber")
        
        # Convert node into a subscriber that matches a publisher's type and name
        self.float32_sub_ = self.create_subscription(
            Float32,
            "/float32",
            self.listen_msg,
            10
        )
    
        print("Initializing subscriber")
    # Define protoccol for receiving message
    def listen_msg(self, float32_msg):
        print(f"Message's data: {float32_msg.data}")

def main():
    rclpy.init()
    subscriber_node = Float32Subscriber()
    try:
        rclpy.spin(subscriber_node)
    except KeyboardInterrupt:
        subscriber_node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()