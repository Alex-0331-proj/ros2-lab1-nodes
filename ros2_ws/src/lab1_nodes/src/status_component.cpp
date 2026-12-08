#include <chrono>
#include <cstdint>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_components/register_node_macro.hpp"

namespace lab1_nodes
{
class StatusComponent final : public rclcpp::Node
{
public:
  explicit StatusComponent(const rclcpp::NodeOptions & options)
  : Node("status_component", options)
  {
    RCLCPP_INFO(get_logger(), "StatusComponent created; executor is ready");
    timer_ = create_wall_timer(
      std::chrono::seconds(2), [this]() {
        RCLCPP_INFO(get_logger(), "Component heartbeat #%lu", ++ticks_);
      });
  }

private:
  std::uint64_t ticks_{0};
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace lab1_nodes

RCLCPP_COMPONENTS_REGISTER_NODE(lab1_nodes::StatusComponent)
