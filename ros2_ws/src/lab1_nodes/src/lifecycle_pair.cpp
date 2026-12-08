#include <chrono>
#include <cstdint>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"

using namespace std::chrono_literals;

namespace lab1_nodes
{
class ManagedCounter final : public rclcpp_lifecycle::LifecycleNode
{
public:
  explicit ManagedCounter(const std::string & name, std::chrono::milliseconds period)
  : rclcpp_lifecycle::LifecycleNode(name), period_(period)
  {
    RCLCPP_INFO(get_logger(), "%s: initialized, state=unconfigured", name.c_str());
  }

private:
  using CallbackReturn =
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override
  {
    count_ = 0;
    timer_ = create_wall_timer(period_, [this]() {
      RCLCPP_INFO(get_logger(), "ACTIVE: tick %lu", ++count_);
    });
    timer_->cancel();
    RCLCPP_INFO(get_logger(), "Configured: timer allocated but stopped");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_activate(const rclcpp_lifecycle::State &) override
  {
    if (!timer_) {return CallbackReturn::FAILURE;}
    timer_->reset();
    RCLCPP_INFO(get_logger(), "Activated: timer started");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override
  {
    if (timer_) {timer_->cancel();}
    RCLCPP_INFO(get_logger(), "Deactivated: timer stopped");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_cleanup(const rclcpp_lifecycle::State &) override
  {
    if (timer_) {timer_->cancel();}
    timer_.reset();
    count_ = 0;
    RCLCPP_INFO(get_logger(), "Cleaned up");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_shutdown(const rclcpp_lifecycle::State &) override
  {
    if (timer_) {timer_->cancel();}
    timer_.reset();
    RCLCPP_INFO(get_logger(), "Finalized");
    return CallbackReturn::SUCCESS;
  }

  std::chrono::milliseconds period_;
  std::uint64_t count_{0};
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace lab1_nodes

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto sensor = std::make_shared<lab1_nodes::ManagedCounter>("sensor_node", 1000ms);
  auto controller = std::make_shared<lab1_nodes::ManagedCounter>("controller_node", 1500ms);
  rclcpp::executors::MultiThreadedExecutor executor;
  executor.add_node(sensor->get_node_base_interface());
  executor.add_node(controller->get_node_base_interface());
  executor.spin();
  rclcpp::shutdown();
  return 0;
}
