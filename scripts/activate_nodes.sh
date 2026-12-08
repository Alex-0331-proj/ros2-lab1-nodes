#!/usr/bin/env bash
set -euo pipefail
# Supervisor: starts node lifecycle transitions after lifecycle_pair is running.
for node in /sensor_node /controller_node; do
  echo "Configuring ${node}"
  ros2 lifecycle set "$node" configure
  echo "Activating ${node}"
  ros2 lifecycle set "$node" activate
  ros2 lifecycle get "$node"
done
