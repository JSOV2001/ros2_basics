#!/usr/bin/env python3
# ROS2 Libraries
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class SerialStringPublisher(Node):
    def __init__(self):
        super().__init__('serial_port_publisher')
        self.string_pub = self.create_publisher(
            String,
            '/serial_port/string',
            10
        )
        self.value_timer = self.create_timer(0.5, self.publish_value)

        self.string_msg = String()
        self.string_data = 0
        self.string_max_data = 25

    def publish_value(self):
        self.string_msg.data = f"{self.string_data}"
        self.string_pub.publish(self.string_msg)

        if self.string_data <= self.string_max_data:
            self.string_data += 1
        else:
            self.string_data = self.string_max_data
        
        print(self.string_msg.data)

def main(args=None):
    rclpy.init(args=args)
    publisher_node = SerialStringPublisher()
    try:
        rclpy.spin(publisher_node)
    except KeyboardInterrupt:
        publisher_node.destroy_node()
        rclpy.try_shutdown()

if __name__ == '__main__':
    main()