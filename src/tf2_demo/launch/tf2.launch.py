from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([

        Node(
            package='tf2_demo',
            executable='broadcaster',
            name='agv_broadcaster',
            output='screen',
        ),

        Node(
            package='tf2_demo',
            executable='listener',
            name='agv_listener',
            output='screen',
        ),

    ])