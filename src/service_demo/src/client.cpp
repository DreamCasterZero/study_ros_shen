#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/srv/add_ints.hpp"

class MyClient : public rclcpp::Node
{
public:
    MyClient() : Node("my_client")
    {
        client_ = this->create_client<custom_interfaces::srv::AddInts>("my_service");
        while(!client_->wait_for_service(std::chrono::seconds(1))){
            RCLCPP_INFO(this->get_logger(), "等待服务端上线...");
        }
        auto request = std::make_shared<custom_interfaces::srv::AddInts::Request>();
        request->a = 10;
        request->b = 20;
        client_->async_send_request(
            request,
            [this](rclcpp::Client<custom_interfaces::srv::AddInts>::SharedFuture future){
                auto response = future.get();
                RCLCPP_INFO(this->get_logger(), "收到结果：sum=%d", response->sum);
                rclcpp::shutdown();
            }
        );
    }

private:
    rclcpp::Client<custom_interfaces::srv::AddInts>::SharedPtr client_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyClient>());
  rclcpp::shutdown();
  return 0;
}