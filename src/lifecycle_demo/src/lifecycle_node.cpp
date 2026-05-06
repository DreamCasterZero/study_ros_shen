#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;
using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

class MyLifecycleNode : public rclcpp_lifecycle::LifecycleNode
{
public:
    MyLifecycleNode() : LifecycleNode("my_lifecycle_node")
    {
        RCLCPP_INFO(get_logger(), "节点已创建，当前状态：Unconfigured");
    }
    // configure：初始化资源，创建发布者
    CallbackReturn on_configure(const rclcpp_lifecycle::State &){
        publisher_ = this->create_publisher<std_msgs::msg::String>("lifecycle_topic", 10);
        timer_ = this->create_wall_timer(1s, 
            [this](){
                if(!publisher_->is_activated()) return;
                auto msg = std_msgs::msg::String();
                msg.data = "来自生命周期节点的消息";
                RCLCPP_INFO(get_logger(), "发布：%s", msg.data.c_str());
                publisher_->publish(msg);
            }
        );
        timer_->cancel();
        RCLCPP_INFO(get_logger(), "on_configure：资源初始化完成");
        return CallbackReturn::SUCCESS;
    }
    // activate：开始工作
    CallbackReturn on_activate(const rclcpp_lifecycle::State & state)
    {
        LifecycleNode::on_activate(state);
        timer_->reset();
        RCLCPP_INFO(get_logger(), "on_activate：节点开始工作");
        return CallbackReturn::SUCCESS;
    }
    // deactivate：暂停工作
    CallbackReturn on_deactivate(const rclcpp_lifecycle::State & state)
    {
        LifecycleNode::on_deactivate(state);  // 停用发布者
        timer_->cancel();                // 停止定时器
        RCLCPP_INFO(get_logger(), "on_deactivate：节点暂停工作");
        return CallbackReturn::SUCCESS;
    }
    // cleanup：释放资源
    CallbackReturn on_cleanup(const rclcpp_lifecycle::State &)
    {
        publisher_.reset();
        timer_.reset();
        RCLCPP_INFO(get_logger(), "on_cleanup：资源已释放");
        return CallbackReturn::SUCCESS;
    }
    // shutdown：关闭节点
    CallbackReturn on_shutdown(const rclcpp_lifecycle::State &)
    {
        RCLCPP_INFO(get_logger(), "on_shutdown：节点关闭");
        return CallbackReturn::SUCCESS;
    }


private:
    rclcpp_lifecycle::LifecyclePublisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<MyLifecycleNode>();
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node->get_node_base_interface());
  executor.spin();
  rclcpp::shutdown();
  return 0;
}