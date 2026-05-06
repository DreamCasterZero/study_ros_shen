#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"
#include "geometry_msgs/msg/transform_stamped.hpp"

using namespace std::chrono_literals;

class AGVListener : public rclcpp::Node
{
public:
    AGVListener() : Node("agv_listener")
    {
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
        timer_ = this->create_wall_timer(500ms, [this]() {
            lookup_transform();
        });
        RCLCPP_INFO(this->get_logger(), "AGV监听者已启动");
    }

private:
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::TimerBase::SharedPtr timer_;
    void lookup_transform()
    {
        try{
            // 查询 agv1_base 相对于 map 的坐标变换
            auto transform = tf_buffer_->lookupTransform(
                "map",        // 目标坐标系
                "agv1_base",  // 源坐标系
                tf2::TimePointZero  // 查询最新的变换
            );
            RCLCPP_INFO(this->get_logger(),
                "AGV位置：x=%.2f y=%.2f",
                transform.transform.translation.x,
                transform.transform.translation.y
            );
        } catch (const tf2::TransformException& ex){
            RCLCPP_WARN(this->get_logger(), "查询失败：%s", ex.what());
        }
    }
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AGVListener>());
  rclcpp::shutdown();
  return 0;
}