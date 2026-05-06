#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "custom_interfaces/action/move.hpp"

using Move = custom_interfaces::action::Move;

class MoveServer : public rclcpp::Node
{
public:
    MoveServer() : Node("move_server")
    {
        server_ = rclcpp_action::create_server<Move>(
          this, "move",
          // 回调1：收到Goal时，决定接不接受
          [this](const rclcpp_action::GoalUUID & uuid,
                  std::shared_ptr<const Move::Goal> goal){
                    RCLCPP_INFO(this->get_logger(), "收到Goal：移动距离 %.2f 米", goal->distance);
                    (void)uuid;
                    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
          },
          // 回调2：收到Cancel请求时，决定接不接受
          [this](std::shared_ptr<rclcpp_action::ServerGoalHandle<Move>> goal_handle){
            RCLCPP_INFO(this->get_logger(), "收到取消请求");
            (void)goal_handle;
            return rclcpp_action::CancelResponse::ACCEPT;
          },
          // 回调3：Goal被接受后，开始执行
          [this](std::shared_ptr<rclcpp_action::ServerGoalHandle<Move>> goal_handle){
            execute(goal_handle);
          }
        );
        RCLCPP_INFO(this->get_logger(), "Action服务端已启动...");
    }

private:
    rclcpp_action::Server<Move>::SharedPtr server_;
    void execute(std::shared_ptr<rclcpp_action::ServerGoalHandle<Move>> goal_handle){
      RCLCPP_INFO(this->get_logger(), "开始执行...");
      const auto goal = goal_handle->get_goal();
      auto feedback = std::make_shared<Move::Feedback>();
      auto result = std::make_shared<Move::Result>();
      double total = goal->distance;   // 目标距离
      double step = 0.1;               // 每步移动0.1米
      double moved = 0.0;              // 已移动距离
      rclcpp::Rate rate(1);
      while (moved < total && rclcpp::ok()){
        // 检查取消
        if (goal_handle->is_canceling()) {
          result->actual_distance = moved;
          goal_handle->canceled(result);
          RCLCPP_INFO(this->get_logger(), "任务取消，已移动 %.2f 米", moved);
          return;
        }
        // 模拟移动
        moved += step;
        feedback->current_distance = moved;
        goal_handle->publish_feedback(feedback);
        RCLCPP_INFO(this->get_logger(), "当前已移动：%.2f / %.2f 米", moved, total);
        rate.sleep();
      }
      // 完成
      result->actual_distance = moved;
      goal_handle->succeed(result);
      RCLCPP_INFO(this->get_logger(), "任务完成！实际移动 %.2f 米", moved);
    }
};


int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MoveServer>());
  rclcpp::shutdown();
  return 0;
}