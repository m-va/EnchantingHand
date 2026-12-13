"""ros2 launch enchanting_hand hand.launch.py [port:=/dev/ttyACM0] [fake:=true]"""
import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    params = os.path.join(get_package_share_directory("enchanting_hand"), "config", "hand.yaml")
    port, fake = LaunchConfiguration("port"), LaunchConfiguration("fake")
    return LaunchDescription([
        DeclareLaunchArgument("port", default_value="", description='serial port ("" = find the Teensy)'),
        DeclareLaunchArgument("fake", default_value="false", description="simulated hand instead of the Teensy"),
        Node(package="enchanting_hand", executable="bridge_node", name="hand_bridge", output="screen",
             parameters=[params, {"port": port}], condition=UnlessCondition(fake)),
        Node(package="enchanting_hand", executable="bridge_node", name="hand_bridge", output="screen",
             parameters=[params, {"port": "fake"}], condition=IfCondition(fake)),
    ])
