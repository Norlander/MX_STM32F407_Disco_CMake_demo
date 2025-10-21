#!/usr/bin/env bash
# -----------------------------------------------------------------------------
# flash_remote.sh
#
# Flash and run a remote STM32 target via SEGGER J-Link connected to a Raspberry Pi.
# -----------------------------------------------------------------------------
#
# Usage:
#   ./flash-stm32-remote.sh firmware.elf [IP] [PORT]
#
# Defaults:
#     IP   = 192.168.50.123
#     PORT = 2336

set -euo pipefail

ELF_FILE="${1:-../build/Debug/MX_STM32F407_Disco_CMake_demo.elf}"
TARGET_IP="${2:-192.168.50.123}"
TARGET_PORT="${3:-2336}"

if [[ -z "$ELF_FILE" ]]; then
    echo "Usage: $0 firmware.elf [IP] [PORT]"
    exit 1
fi

if [[ ! -f "$ELF_FILE" ]]; then
    echo "Error: ELF file '$ELF_FILE' not found."
    exit 1
fi

# === Command ===
cube arm-none-eabi-gdb -q "$ELF_FILE" \
  -ex "target remote ${TARGET_IP}:${TARGET_PORT}" \
  -ex "load" \
  -ex "monitor reset" \
  -ex "monitor go" \
  -ex "shell sleep 1" \
  -ex "disconnect" \
  -ex "quit"