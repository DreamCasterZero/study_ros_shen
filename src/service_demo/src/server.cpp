#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/srv/add_ints.hpp"

class MyServer : public rclcpp::Node
{
public:
    MyServer() : Node("my_server")
    {
        server_ = this->create_service<custom_interfaces::srv::AddInts>(
            "add_ints",
            [this](
                const custom_interfaces::srv::AddInts::Request::SharedPtr request,
                custom_interfaces::srv::AddInts::Response::SharedPtr response
            ){
                RCLCPP_INFO(this->get_logger(), "收到请求：a=%d b=%d",
          request->a, request->b);
          // 计算结果
                response->sum = request->a + request->b;
                RCLCPP_INFO(this->get_logger(), "返回结果：sum=%d", response->sum);
            }
        );
        RCLCPP_INFO(this->get_logger(), "服务已启动，等待请求...");
    }

private:
    rclcpp::Service<custom_interfaces::srv::AddInts>::SharedPtr server_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyServer>());
  rclcpp::shutdown();
  return 0;
}