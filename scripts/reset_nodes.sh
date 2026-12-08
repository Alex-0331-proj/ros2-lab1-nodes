#!/usr/bin/env bash
set -euo pipefail
for node in /sensor_node /controller_node; do
  ros2 lifecycle set "$node" deactivate
  ros2 lifecycle set "$node" cleanup
  ros2 lifecycle get "$node"
done
