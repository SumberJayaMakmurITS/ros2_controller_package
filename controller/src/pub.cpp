#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;

class Controller : public rclcpp::Node
{
public:
  Controller()
  : Node("controller"), count_(0)
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
    serial_publisher_ = this->create_publisher<std_msgs::msg::String>("/serial_data", 10);
    timer_ = this->create_wall_timer(20ms, std::bind(&Controller::timer_callback,this));
    subscription_ = this->create_subscription<sensor_msgs::msg::Joy>("/joy", 10, std::bind(&Controller::joy_callback, this, _1));
  }

private:

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr serial_publisher_;
  rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_;

  size_t count_;
  double x_ = 0.0;
  double y_ = 0.0;
  double yaw_ = 0.0;
  double depth_ = 0.0;
  double START_ = 0.0;
  double STOP_ = 0.0;
  double KILL_ = 0.0;
  std::string command="EMPTY";
  void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg){
    if (msg->axes.size() < 6 || msg->buttons.size() < 11) {
      return;
    }
    START_ = msg->buttons[1];
    STOP_ = msg->buttons[0];
    KILL_ = msg->buttons[2];
    x_ = msg->axes[1];
    y_ = msg->axes[0];
    yaw_ = msg->axes[3];
    depth_ = msg->buttons[10] - msg->buttons[9];
  }
  void timer_callback(){
    geometry_msgs::msg::Twist message;
    message.linear.x = x_;
    message.linear.y = y_;
    message.linear.z = depth_;
    message.angular.z = yaw_;

    RCLCPP_INFO(this->get_logger(), "x=%.2f y=%.2f yaw=%.2f",
      message.linear.x, message.linear.y, message.angular.z);

    publisher_->publish(message);

    std_msgs::msg::String msg;
    if (static_cast<int>(START_)) {
      command="START";
    } else if (static_cast<int>(STOP_)){
      command="STOP";
    } else if (static_cast<int>(KILL_)){
      command="KILL";
    } 
    msg.data = command;
    serial_publisher_->publish(msg);
  }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Controller>());
  rclcpp::shutdown();
  return 0;
}
