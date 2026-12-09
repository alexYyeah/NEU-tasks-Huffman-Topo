# 开发指南

安装 C++17 编译器和 CMake 3.16+。在根目录运行 `cmake -S . -B build`、`cmake --build build --config Debug`、`ctest --test-dir build -C Debug --output-on-failure`。

建议按功能创建 feature 分支，通过 PR 审查后合并。初始化的测试只检查启动，不代表算法通过验收。TODO 模块需由负责人实现并补充测试。
