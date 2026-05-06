from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        
        Node(
            package='topic_demo',
            executable='publisher',
            name='my_publisher',
            output='screen',
            parameters=[{
                'publish_frequency': 1.0,
                'name': '张三',
                'age': 18,
                'height': 1.75
            }]
        ),

        Node(
            package='topic_demo',
            executable='subscriber',
            name='my_subscriber',
            output='screen',
        ),

    ])