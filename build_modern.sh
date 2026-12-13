#!/usr/bin/env bash
set -e

cd "$(dirname "$0")/modern_landscape"
if command -v cmake >/dev/null 2>&1; then
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    BIN_PATH="build/modern_landscape"
else
    echo "===> Không tìm thấy cmake, đang biên dịch trực tiếp bằng g++..."
    g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude src/main.cpp src/glad.c -lglfw -lGL -ldl -lpthread -o modern_landscape
    BIN_PATH="modern_landscape"
fi

cp "$BIN_PATH" /tmp/modern_app && mv -f /tmp/modern_app ../modern_app
chmod +x ../modern_app
echo "===> Hoàn tất! Bạn có thể chạy: ./modern_app"
