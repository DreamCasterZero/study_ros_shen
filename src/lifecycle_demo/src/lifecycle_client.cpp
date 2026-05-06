#include "rclcpp/rclcpp.hpp"
#include "lifecycle_msgs/srv/change_state.hpp"
#include "lifecycle_msgs/srv/get_state.hpp"

using namespace std::chrono_literals;

class LifecycleClient : public rclcpp::Node
{
public:
    LifecycleClient() : Node("lifecycle_client")
    {
        change_state_client_ = this->create_client<lifecycle_msgs::srv::ChangeState>(
            "/my_lifecycle_node/change_state"
        );
        get_state_client_ = this->create_client<lifecycle_msgs::srv::GetState>(
            "/my_lifecycle_node/get_state"
        );
        while (!change_state_client_->wait_for_service())
        {
            RCLCPP_INFO(get_logger(), "等待lifecycle节点上线...");
        }
        change_state(lifecycle_msgs::msg::Transition::TRANSITION_CONFIGURE);
        std::this_thread::sleep_for(2s);
        change_state(lifecycle_msgs::msg::Transition::TRANSITION_ACTIVATE);
        std::this_thread::sleep_for(5s);

        change_state(lifecycle_msgs::msg::Transition::TRANSITION_DEACTIVATE);
        std::this_thread::sleep_for(2s);

        change_state(lifecycle_msgs::msg::Transition::TRANSITION_CLEANUP);
        std::this_thread::sleep_for(1s);
        change_state(lifecycle_msgs::msg::Transition::TRANSITION_UNCONFIGURED_SHUTDOWN);

        
    }

private:
    rclcpp::Client<lifecycle_msgs::srv::ChangeState>::SharedPtr change_state_client_;
    rclcpp::Client<lifecycle_msgs::srv::GetState>::SharedPtr get_state_client_;
    void change_state(uint8_t transition)
    {
        auto request = std::make_shared<lifecycle_msgs::srv::ChangeState::Request>();
        request->transition.id = transition;
        auto future = change_state_client_->async_send_request(request);
        if(rclcpp::spin_until_future_complete(this->get_node_base_interface(),future) == rclcpp::FutureReturnCode::SUCCESS){
            RCLCPP_INFO(get_logger(), "状态切换成功：transition_id=%d", transition);
        }else{
            RCLCPP_ERROR(get_logger(), "状态切换失败");
        }
    }
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LifecycleClient>());
  rclcpp::shutdown();
  return 0;
}