#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.h"

using namespace std::chrono_literals;

class AGVBroadcaster : public rclcpp::Node
{
public:
    AGVBroadcaster() : Node("agv_broadcaster"), x_(0.0), y_(0.0), angle_(0.0)
    {
        broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        timer_ = this->create_wall_timer(100ms, [this]() {
            broadcast_transform();
        });
        RCLCPP_INFO(this->get_logger(), "AGV广播者已启动");
    }

private:
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
    double x_, y_, angle_;
    void broadcast_transform(){
        // 模拟 AGV 匀速移动
        x_ += 0.01;
        y_ += 0.005;
        angle_ += 0.01;

        geometry_msgs::msg::TransformStamped transform;
        transform.header.stamp = this->now();
        transform.header.frame_id = "map";
        transform.child_frame_id = "agv1_base";
        transform.transform.translation.x = x_;
        transform.transform.translation.y = y_;
        transform.transform.translation.z = 0.0;    

        tf2::Quaternion q;
        q.setRPY(0,0,angle_);
        transform.transform.rotation.x = q.x();
        transform.transform.rotation.y = q.y();
        transform.transform.rotation.z = q.z();
        transform.transform.rotation.w = q.w();

        broadcaster_->sendTransform(transform);
    }
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AGVBroadcaster>());
  rclcpp::shutdown();
  return 0;
}   