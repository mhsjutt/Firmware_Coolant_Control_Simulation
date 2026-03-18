#!/usr/bin/env bash
set -e

# Example run with parameters
./build/firmware.exe \
  --setpointC 60 \
  --fanOnC 50 \
  --fanOffC 45 \
  --pMin 80 \
  --pMax 250 \
  --hotMaxC 75 \
  --durationS 20