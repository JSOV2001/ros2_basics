#!/usr/bin/env python3
# ROS2 Libraries
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class SerialTwoLedWriter(Node):
    def __init__(self):
        super().__init__('serial_two_led_writer')
        self.string_pub = self.create_publisher(String, '/serial_port/value', 10)
        self.string_timer = self.create_timer(1.0, self.publish_string)

        self.string_msg = String()
        self.led1_bright = 0
        self.led1_max_bright = 25
        self.led2_bright = 0
        self.led2_max_bright = 25
        
    def publish_string(self):
        self.string_msg.data = f"{self.led1_bright} {self.led1_bright}"

        if self.led1_bright < 10 and self.led2_bright < 10:
            self.string_msg.data = f"0{self.led1_bright} 0{self.led2_bright}"

        elif self.led1_bright < 10 and self.led2_bright >= 10:
            self.string_msg.data = f"0{self.led1_bright} {self.led2_bright}"

        elif self.led1_bright >= 10 and self.led2_bright < 10:
            self.string_msg.data = f"{self.led1_bright} 0{self.led2_bright}"

        elif self.led1_bright >= 10 and self.led2_bright >= 10:
            self.string_msg.data = f"{self.led1_bright} {self.led2_bright}"
        
        print(self.string_msg.data)
        self.string_pub.publish(self.string_msg)

        if self.led1_bright >= self.led1_max_bright:
            self.led1_bright = self.led1_max_bright
        else:
            self.led1_bright += 1
        
        if self.led2_bright >= self.led2_max_bright:
            self.led2_bright = self.led2_max_bright
        else:
            self.led2_bright += 1

def main():
    rclpy.init()
    writer_node = SerialTwoLedWriter()
    try:
        rclpy.spin(writer_node)
    except KeyboardInterrupt:
        writer_node.destroy_node()
        rclpy.try_shutdown()

if __name__ == '__main__':
    main()