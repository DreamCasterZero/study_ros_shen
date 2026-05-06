#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/msg/person.hpp"

using namespace std::chrono_literals;
class MyPublisher : public rclcpp::Node
{
public:
    MyPublisher() : Node("my_publisher")
    {
        // 声明参数，第一个是参数名，第二个是默认值
        this->declare_parameter("publish_frequency", 1.0);
        this->declare_parameter("name", "张三");
        this->declare_parameter("age", 18);
        this->declare_parameter("height", 1.75);
        // 读取参数
        double frequency = this->get_parameter("publish_frequency").as_double();

        // 创建发布者，话题名 "chatter"，队列长度 10
        publisher_ = this->create_publisher<custom_interfaces::msg::Person>("person_info", 10);
        // 用参数控制发布频率
        int period_ms = static_cast<int>(1000.0 / frequency);
        // 定时器，每1秒发一次
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(period_ms),
            [this](){
                // 每次发布前重新读取参数，支持动态修改
                auto msg = custom_interfaces::msg::Person();
                msg.name   = this->get_parameter("name").as_string();
                msg.age    = this->get_parameter("age").as_int();
                msg.height = this->get_parameter("height").as_double();
                RCLCPP_INFO(this->get_logger(), "发布：name=%s age=%d height=%.2f",
                    msg.name.c_str(), msg.age, msg.height);
                publisher_->publish(msg);
            }
        );
        RCLCPP_INFO(this->get_logger(), "发布频率: %.1f Hz", frequency);
    }

private:
    // void timer_callback()
    // {
    //     auto msg = std_msgs::msg::String();
    //     msg.data = "hello ros2!";
    //     RCLCPP_INFO(this->get_logger(), "发布：‘%s’", msg.data.c_str());
    //     publisher_->publish(msg);
    // }

    rclcpp::Publisher<custom_interfaces::msg::Person>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char* argv[]){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MyPublisher>());
    rclcpp::shutdown();
    return 0;
}