#!/usr/bin/env python3
# ROS2 Libraries
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

# Python Libraries
import serial

class SerialPortSubscriber(Node):
    def __init__(self):
        super().__init__('serial_port_subscriber')

        # Subscribe to listen the variable to control
        self.string_sub = self.create_subscription(
            String,
            '/serial_port/string',
            self.listen_msg,
            10
        )
        self.string_msg = String()

        # Define serial port's information
        self.serial_port = "/dev/ttyACM0"
        self.serial_baudrate = 9600
        self.serial = serial.Serial(
            self.serial_port, 
            self.serial_baudrate, 
            timeout=10
        )

    def listen_msg(self, string_msg):
        self.string_msg = string_msg
        self.write_into_serial_port(self.string_msg.data)
        print(f"{self.string_msg.data}")
    
    def write_into_serial_port(self, string_data):
        # As a common practice,
        # save ROS2 message data into a variable 
        data_out = str(string_data)
        
        # Write ROS2 message data into serial port
        self.serial.write(bytes(data_out, 'utf-8'))

def main(args=None):
    rclpy.init(args=args)
    writer_node = SerialPortSubscriber()
    try:
        rclpy.spin(writer_node)
    except KeyboardInterrupt:
        writer_node.destroy_node()
        rclpy.try_shutdown()

if __name__ == '__main__':
    main()