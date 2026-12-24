#!/usr/bin/env bash
# 一键编译并运行 A5 × B11「排课 + 归档」联动演示
# 在仓库根目录执行：bash demo/build_and_run.sh
set -e
cd "$(dirname "$0")/.."          # 切到仓库根目录

echo "① 构建 A5 / B11 核心库..."
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4

echo "② 编译联动演示程序（同时链接 a5_core 与 b11_core）..."
g++ -std=c++17 -O2 -Wall -Wextra \
    -I A5-Huffman/include -I B11-Topo/include \
    demo/link_demo.cpp \
    build/A5-Huffman/liba5_core.a \
    build/B11-Topo/libb11_core.a \
    -o build/link_demo

echo "③ 清理旧产物并运行三个联动场景..."
rm -f schedule_*.txt schedule_*.huf
./build/link_demo
