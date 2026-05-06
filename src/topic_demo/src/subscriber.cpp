#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/msg/person.hpp"

using namespace std::chrono_literals;

class MySubscriber : public rclcpp::Node
{
public:
    MySubscriber() : Node("my_subscriber")
    {
        subscription_ = this->create_subscription<custom_interfaces::msg::Person>(
            "person_info", 10,
            [this](const custom_interfaces::msg::Person::SharedPtr msg){
                RCLCPP_INFO(this->get_logger(), "收到：name=%s age=%d height=%.2f",
                    msg->name.c_str(), msg->age, msg->height);
            }
        );
    }

private:
    rclcpp::Subscription<custom_interfaces::msg::Person>::SharedPtr subscription_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MySubscriber>());
  rclcpp::shutdown();
  return 0;
}