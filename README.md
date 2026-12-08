# Лабораторна робота №1 — Вступ до ROS 2, вузли

Середовище: Ubuntu 24.04, ROS 2 Jazzy, C++17, colcon; Dockerfile наданий для відтворення.

## Збирання у ROS 2 / Docker контейнері

```bash
source /opt/ros/jazzy/setup.bash
cd ros2_ws
colcon build --symlink-install
source install/setup.bash
```

## Вікно термінала 1: компонент

```bash
ros2 run rclcpp_components component_container
```

## Вікно термінала 2: завантаження компонента

```bash
ros2 component list
ros2 component load /ComponentManager lab1_nodes lab1_nodes::StatusComponent
ros2 node list
```

## Вікно термінала 3: два Lifecycle-вузли

```bash
ros2 run lab1_nodes lifecycle_pair
```

## Вікно термінала 4: стани та супервізор

```bash
ros2 lifecycle nodes
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
bash ../scripts/activate_nodes.sh
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
bash ../scripts/reset_nodes.sh
```

Після configure вузли inactive, після activate active. За стану active обидва вузли
періодично виводять лічильник. Компонент після завантаження в component_container
пише heartbeat у стандартний лог контейнера.

## Docker згодом (не обов'язково встановлювати зараз)

```bash
docker build -t ros2-lab1 .
docker run --rm -it --network host ros2-lab1 bash
```

У контейнері скрипти розміщено за шляхом `/workspace/ros2_ws/scripts`, тому запускати їх можна як `bash scripts/activate_nodes.sh`.

Для кількох терміналів у контейнері: `docker exec -it <container_id> bash`.
