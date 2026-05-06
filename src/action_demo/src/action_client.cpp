#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "action_tutorials_interfaces/action/fibonacci.hpp"

using Fibonacci = action_tutorials_interfaces::action::Fibonacci;

class FibonacciClient : public rclcpp::Node
{
public:
    FibonacciClient() : Node("fibonacci_client")
    {
        client_ = rclcpp_action::create_client<Fibonacci>(this, "fibonacci");
        while(!client_->wait_for_action_server(std::chrono::seconds(1))){
            RCLCPP_INFO(this->get_logger(), "等待Action服务端上线...");
        }
        auto goal = Fibonacci::Goal();
        goal.order = 10;
        auto send_goal_options = rclcpp_action::Client<Fibonacci>::SendGoalOptions();
        send_goal_options.goal_response_callback = 
        [this](const rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr & goal_handle){
            if(!goal_handle){
                RCLCPP_INFO(this->get_logger(), "Goal被服务端拒绝");
            }else{
                RCLCPP_INFO(this->get_logger(), "Goal被服务端接受，开始执行...");
            }
        };
        send_goal_options.feedback_callback = 
        [this](
            rclcpp_action::ClientGoalHandle<Fibonacci>::SharedPtr,
            const std::shared_ptr<const Fibonacci::Feedback> feedback
        ){
            // 打印当前数列最后一个数
        RCLCPP_INFO(this->get_logger(), "收到反馈，当前最新数：%d",
          feedback->partial_sequence.back()
        );
        };
        send_goal_options.result_callback = 
        [this](const rclcpp_action::ClientGoalHandle<Fibonacci>::WrappedResult & wrapped_result){
            switch (wrapped_result.code){
                case rclcpp_action::ResultCode::SUCCEEDED:
                    RCLCPP_INFO(this->get_logger(), "任务完成！最终数列：");
                    for (auto num : wrapped_result.result->sequence) {
                    RCLCPP_INFO(this->get_logger(), "%d", num);
                    }
                    break;
                case rclcpp_action::ResultCode::CANCELED:
                    RCLCPP_INFO(this->get_logger(), "任务被取消");
                    break;
                case rclcpp_action::ResultCode::ABORTED:
                    RCLCPP_INFO(this->get_logger(), "任务失败");
                    break;
                default:
                    break;
            }
            rclcpp::shutdown();
        };
        client_->async_send_goal(goal, send_goal_options);
        RCLCPP_INFO(this->get_logger(), "已发送Goal，等待结果...");
    }


private:
    rclcpp_action::Client<Fibonacci>::SharedPtr client_;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FibonacciClient>());
  rclcpp::shutdown();
  return 0;
}