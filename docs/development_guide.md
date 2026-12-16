# 开发指南

安装 C++17 编译器和 CMake 3.16+。从最新 main 建功能分支，修改接口时同步文档和测试。通过 PR 审查后再合并。

在根目录执行以下命令。A5 可单独构建，步骤见 A5-Huffman/README.md。使用 CMake 3.16 至 3.19 时可进入 build 目录执行 ctest -C Debug --output-on-failure。

~~~sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
~~~

A5 的 input、read_file、tree、format、codec、menu 六项测试覆盖输入、往返、错误处理及菜单。菜单使用脚本输入、EOF 和超时保护。B11 目前仅检查启动。Clang 或 GCC 可在独立目录检查全仓警告、地址错误和未定义行为。

~~~sh
cmake -S . -B build-sanitize -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer"
cmake --build build-sanitize
ctest --test-dir build-sanitize --output-on-failure
~~~
