FROM ros:jazzy-ros-base
SHELL ["/bin/bash", "-c"]
RUN apt-get update && apt-get install -y --no-install-recommends \
    python3-colcon-common-extensions ros-jazzy-rclcpp-components \
    ros-jazzy-rclcpp-lifecycle ros-jazzy-ros2component \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /workspace/ros2_ws
COPY ros2_ws/src ./src
COPY scripts ./scripts
RUN source /opt/ros/jazzy/setup.bash && colcon build --symlink-install
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh
ENTRYPOINT ["/entrypoint.sh"]
CMD ["bash"]
