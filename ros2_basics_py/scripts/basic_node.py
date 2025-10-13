#!/usr/bin/env python3
# Import ROS2 Python package
import rclpy # ROS Client Library in Python
from rclpy.node import Node # Class with basic ROS2 functionalities 

# Define node's attributes and methods
class Basic(Node): # ROS2 functionalities comes from inherintace
    def __init__(self):
        # Assign a name to the node
        super().__init__("basic")

def main():
    # Initialize ROS2 communications
    rclpy.init()

    # Initialize node
    node = Basic()
    try:
        # Keep the node running indefinitively 
        rclpy.spin(node)
    # Shutdown node only by user's command
    except KeyboardInterrupt: # Ctrl + C
        # Destroy the node explicitly,
        # with no risk of left-over processes
        node.destroy_node()
        rclpy.shutdown()

if __name__ == "__main__":
    main()