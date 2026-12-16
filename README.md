# NEU-tasks-Huffman-Topo

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![Build](https://img.shields.io/badge/Build-CMake-green)
![Team](https://img.shields.io/badge/Team-3%20Members-orange)
![Status](https://img.shields.io/badge/Status-Under%20Development-yellow)

## 一、项目介绍

本仓库用于东北大学数据结构课程设计的团队协作开发，包含以下两个课题：

- **A5：哈夫曼压缩软件设计**
- **B11：基于紧缩图的邻接表的拓扑排序**

项目采用 C++17 进行开发，使用 CMake 管理构建流程，使用 Git 和 GitHub 进行版本管理与团队协作。

A5 已接通压缩、解压和查询菜单，详见 [操作示例](A5-Huffman/README.md)。B11 可单独构建和启动，图算法及性能实验待完成。

## 二、项目目录结构

```text
NEU-tasks-Huffman-Topo/
├── README.md
├── CMakeLists.txt
├── .gitignore
├── .clang-format
│
├── .github/
│   └── workflows/
│       └── ci.yml
│
├── A5-Huffman/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── include/
│   │   ├── huffman.h
│   │   ├── frequency.h
│   │   ├── aux_output.h
│   │   ├── codec.h
│   │   ├── bit_stream.h
│   │   ├── file_format.h
│   │   ├── input.h
│   │   └── query.h
│   ├── src/
│   │   ├── main.cpp
│   │   ├── huffman.cpp
│   │   ├── archive_info.cpp
│   │   ├── aux_output.cpp
│   │   ├── codec.cpp
│   │   ├── bit_stream.cpp
│   │   ├── file_format.cpp
│   │   ├── input.cpp
│   │   ├── query.cpp
│   │   └── ui_main.cpp
│   ├── tests/
│   │   ├── test_input.cpp / test_read_file.cpp
│   │   ├── menu.cmake / test_support.h
│   │   ├── test_tree.cpp
│   │   ├── test_codec.cpp
│   │   └── test_format.cpp
│   ├── benchmarks/
│   └── samples/
│
├── B11-Topo/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── include/
│   │   ├── csr_graph.h
│   │   ├── topo_sort.h
│   │   ├── cycle_detection.h
│   │   ├── graph_input.h
│   │   └── graph_update.h
│   ├── src/
│   │   ├── main.cpp
│   │   ├── csr_graph.cpp
│   │   ├── topo_sort.cpp
│   │   ├── cycle_detection.cpp
│   │   ├── graph_input.cpp
│   │   ├── graph_update.cpp
│   │   └── ui_main.cpp
│   ├── tests/
│   │   ├── test_csr.cpp
│   │   ├── test_topo.cpp
│   │   └── test_cycle.cpp
│   ├── benchmarks/
│   └── samples/
│
├── docs/
│   ├── architecture.md
│   ├── a5_format.md
│   ├── interfaces.md
│   ├── task_assignment.md
│   ├── development_guide.md
│   └── report/
│
└── scripts/
    ├── build.sh
    ├── build.ps1
    └── test.sh
```

## 三、文件夹功能说明

### 3.1 根目录

根目录负责整个项目的统一管理，包括项目说明、编译配置、代码规范和版本控制。

| 文件或文件夹 | 作用 |
| --- | --- |
| `README.md` | 项目总说明，介绍项目结构、开发规范、团队分工及使用方法 |
| `CMakeLists.txt` | 项目总构建配置，统一管理 A5 和 B11 的编译 |
| `.gitignore` | 配置 Git 忽略规则，避免上传编译产物、缓存和临时文件 |
| `.clang-format` | 统一团队的 C++ 代码格式 |
| `.github/` | 存放 GitHub 相关的自动化配置 |
| `A5-Huffman/` | 存放 A5 哈夫曼压缩软件的全部代码及相关资源 |
| `B11-Topo/` | 存放 B11 紧缩邻接表拓扑排序的全部代码及相关资源 |
| `docs/` | 存放项目设计文档、接口规范和课程设计报告 |
| `scripts/` | 存放自动编译、测试等辅助脚本 |

### 3.2 `.github/` — GitHub 自动化配置

用于管理 GitHub 仓库的自动化工作流程。

| 路径 | 作用 |
| --- | --- |
| `.github/` | GitHub 专用配置目录 |
| `.github/workflows/` | 存放 GitHub Actions 工作流 |
| `.github/workflows/ci.yml` | 配置自动编译与测试，在代码提交或 Pull Request 时检查项目 |

通过持续集成（CI），可以及时发现代码无法编译、测试失败等问题。

### 3.3 `A5-Huffman/` — 哈夫曼压缩软件

该目录是 A5 课题的独立工程，负责实现基于静态链表二叉树的哈夫曼编码、文件压缩与解压功能。

| 文件夹 | 作用 |
| --- | --- |
| `include/` | 存放头文件，定义数据结构、类、函数声明和模块接口 |
| `src/` | 存放 C++ 源文件，实现哈夫曼树、编码、译码、文件读写及交互界面 |
| `tests/` | 存放单元测试和功能测试，验证算法与文件压缩的正确性 |
| `benchmarks/` | 预留性能测试目录，后续测量压缩率、压缩耗时、解压耗时与空间开销 |
| `samples/` | 提供 basic.txt，BMP 和二进制用例由测试生成 |

目录中的 `CMakeLists.txt` 用于管理 A5 的独立编译，`README.md` 用于记录 A5 的详细设计与操作方法。

### 3.4 `B11-Topo/` — 紧缩邻接表拓扑排序（预留）

该目录是 B11 课题的独立工程，负责实现紧缩邻接表（CSR）、基于栈的 Kahn 拓扑排序以及环检测。

| 文件夹 | 作用 |
| --- | --- |
| `include/` | 存放图结构定义、拓扑排序函数声明和模块接口 |
| `src/` | 存放 CSR 建图、拓扑排序、环检测、图输入及查询更新的具体实现 |
| `tests/` | 验证 CSR 构建、拓扑序合法性、环检测和边界情况 |
| `benchmarks/` | 对比 CSR、普通邻接表及邻接矩阵的时间和空间性能 |
| `samples/` | 存放有向无环图、有环图、自环图及其他测试图数据 |

目录中的 `CMakeLists.txt` 用于管理 B11 的独立编译，`README.md` 用于记录 B11 的详细设计与操作方法。

### 3.5 `docs/` — 项目文档

用于集中管理团队协作过程中产生的设计文档和课程设计报告。

| 文件或文件夹 | 作用 |
| --- | --- |
| `architecture.md` | 记录整体系统架构、模块划分和模块依赖关系 |
| `a5_format.md` | 定义 `.huf` 压缩文件格式，包括文件头、频率表、字节序和位序 |
| `interfaces.md` | 记录两个课题的公共接口、参数、返回值及调用约定 |
| `task_assignment.md` | 记录三位成员的任务分配、开发计划和交付要求 |
| `development_guide.md` | 记录环境配置、代码规范、Git 操作和协作流程 |
| `report/` | 存放课程设计报告、算法流程图、实验图表和答辩材料 |

所有涉及跨模块的接口修改，应及时同步到对应文档中。

### 3.6 `scripts/` — 自动化工具

用于简化开发过程中重复性的编译、测试操作。

| 文件 | 作用 |
| --- | --- |
| `build.sh` | macOS 和 Linux 环境下的自动编译脚本 |
| `build.ps1` | Windows PowerShell 环境下的自动编译脚本 |
| `test.sh` | macOS 和 Linux 环境下的自动化测试脚本 |

## 四、核心源文件功能说明

### 4.1 A5 哈夫曼压缩软件

| 模块文件 | 主要功能 |
| --- | --- |
| `huffman.h/.cpp` | 统计 256 种字节的出现频率，定义静态链表二叉树，构造哈夫曼树并生成编码表 |
| `frequency.h` | 定义字节、频率表和码表，统计函数在 huffman.cpp |
| `codec.h/.cpp` | 实现哈夫曼编码、压缩、译码和解压核心逻辑 |
| `bit_stream.h/.cpp` | 实现比特流的逐位读取、写入和末尾补位 |
| `file_format.h/.cpp` | 实现 `.huf` 文件头、频率表及压缩数据的读写 |
| `input.h/.cpp` | 实现人工输入、文件输入和随机数据生成 |
| `query.h/.cpp` | 实现频率查询、编码查询、压缩信息查询与数据更新 |
| `archive_info.cpp` | 读包校验、统计原始大小和压缩率 |
| `aux_output.h/.cpp` | 将码表保存为制表符分隔的文本 |
| `ui_main.cpp` | 实现控制台菜单、用户交互及结果展示 |
| `main.cpp` | A5 程序入口 |
| `test_tree.cpp` | 测试建树和哈夫曼编码的正确性 |
| `test_codec.cpp` | 测试压缩与解压的往返一致性 |
| `test_format.cpp` | 测试压缩文件格式、读写及异常处理 |

### 4.2 B11 紧缩邻接表拓扑排序（后续计划）

| 模块文件 | 主要功能 |
| --- | --- |
| `csr_graph.h/.cpp` | 定义 CSRGraph，实现紧缩邻接表的构建和基本访问 |
| `topo_sort.h/.cpp` | 实现基于 STL 栈的 Kahn 拓扑排序及序列合法性检查 |
| `cycle_detection.h/.cpp` | 实现环检测，可扩展 DFS 三色标记与环路径输出 |
| `graph_input.h/.cpp` | 实现人工输入、文件读图及随机图生成 |
| `graph_update.h/.cpp` | 实现图查询、动态加边、删边与重新建图等扩展功能 |
| `archive_info.cpp` | 读包校验、统计原始大小和压缩率 |
| `aux_output.h/.cpp` | 将码表保存为制表符分隔的文本 |
| `ui_main.cpp` | 实现控制台菜单、CSR 信息和排序结果展示 |
| `main.cpp` | B11 程序入口 |
| `test_csr.cpp` | 测试 CSR 构建及 h、list 数组的正确性 |
| `test_topo.cpp` | 测试拓扑排序结果的合法性 |
| `test_cycle.cpp` | 测试自环、二元环、长环等有环情况 |

## 五、核心技术路线

### 5.1 A5 哈夫曼压缩

```mermaid
flowchart TD
    A[原始数据输入] --> B[字节频率统计]
    B --> C[构造静态链表哈夫曼树]
    C --> D[生成哈夫曼编码表]
    D --> E[比特流编码]
    E --> F[保存 HUF 压缩文件]
    F --> G[读取文件头和频率表]
    G --> H[重建哈夫曼树]
    H --> I[逐位译码]
    I --> J[还原原始文件]
    J --> K[逐字节一致性验证]
```

核心技术：

- 静态链表二叉树
- 哈夫曼树及哈夫曼编码
- 无损文件压缩
- 二进制文件读写
- 比特流操作
- 压缩文件格式设计
- 压缩率与性能分析

### 5.2 B11 拓扑排序

```mermaid
flowchart TD
    A[输入有向图] --> B[统计入度和出度]
    B --> C[计算前缀和]
    C --> D[构造 CSR 紧缩邻接表]
    D --> E[零入度顶点入栈]
    E --> F[执行 Kahn 拓扑排序]
    F --> G{输出顶点数等于 n}
    G -->|是| H[输出合法拓扑序列]
    G -->|否| I[报告图中存在环]
```

核心技术：

- 紧缩邻接表 CSR
- STL vector 容器
- STL stack 容器
- Kahn 拓扑排序算法
- 有向图环检测
- 时间与空间复杂度分析
- 不同图存储结构的性能对比

## 六、团队任务分配

项目由三名成员共同完成，所有成员均参与两个课题的开发。

| 成员 | A5 主要任务 | B11 主要任务 |
| --- | --- | --- |
| 甲（组长） | 频率统计、哈夫曼树、编码译码、比特流 | 性能对比、查询更新扩展、项目集成 |
| 乙 | 压缩文件格式、文件读写、输入模块、界面 | 图输入、CSR 构建 |
| 丙 | 查询更新、功能测试、性能评估 | Kahn 栈排序、环检测、结果展示和测试 |

详细任务分配见 `docs/task_assignment.md`。


### 6.1 组员负责的目录与文件（开发导航）

> 甲、乙、丙为暂定代号，后续可替换为真实姓名。两个课题的 `include/` 和 `src/` 均为共享目录，按模块文件划分责任，不由某一人独占整个目录。

| 组员 | 负责路径（相对仓库根目录） | 任务 |
| --- | --- | --- |
| **甲（组长）** | [A5-Huffman/include/](A5-Huffman/include/) 与 [A5-Huffman/src/](A5-Huffman/src/) 中的 `frequency`、`huffman`、`codec`、`bit_stream` 对应 .h/.cpp | 频率统计、静态链表建树、码表、编解码及比特流 |
| **甲** | [B11-Topo/benchmarks/](B11-Topo/benchmarks/) | CSR 与普通邻接表等性能对比 |
| **甲** | [B11-Topo/include/graph_update.h](B11-Topo/include/graph_update.h)、[B11-Topo/src/graph_update.cpp](B11-Topo/src/graph_update.cpp) | 图查询与动态更新（扩展） |
| **乙** | [A5-Huffman/include/](A5-Huffman/include/) 与 [A5-Huffman/src/](A5-Huffman/src/) 中的 `file_format`、`aux_output`、`input` 对应 .h/.cpp，以及 `main.cpp`、`ui_main.cpp` | 文件格式、三种输入及 A5 菜单 |
| **乙** | [B11-Topo/include/](B11-Topo/include/) 与 [B11-Topo/src/](B11-Topo/src/) 中的 `csr_graph`、`graph_input` 对应 .h/.cpp | 图输入与 CSR 构建 |
| **乙** | [docs/a5_format.md](docs/a5_format.md) | HUF 文件格式规范 |
| **丙** | [A5-Huffman/include/query.h](A5-Huffman/include/query.h)、[A5-Huffman/src/query.cpp](A5-Huffman/src/query.cpp) 和 [archive_info.cpp](A5-Huffman/src/archive_info.cpp) | A5 查询与更新 |
| **丙** | [A5-Huffman/tests/](A5-Huffman/tests/)、[A5-Huffman/benchmarks/](A5-Huffman/benchmarks/) | A5 测试与性能评估 |
| **丙** | [B11-Topo/include/](B11-Topo/include/) 与 [B11-Topo/src/](B11-Topo/src/) 中的 `topo_sort`、`cycle_detection` 对应 .h/.cpp，以及 `main.cpp`、`ui_main.cpp` | Kahn 栈排序、报环、结果展示；DFS 为扩展 |
| **丙** | [B11-Topo/tests/](B11-Topo/tests/) | B11 正确性与边界测试 |

### 6.2 公共目录与协作规则

| 路径 | 建议维护方式 |
| --- | --- |
| [docs/](docs/) | 甲负责架构与统稿，乙维护文件格式与工程说明，丙维护测试记录；各自更新负责模块的接口说明 |
| [docs/report/](docs/report/) | 三人共同撰写各自模块报告，甲统稿 |
| [A5-Huffman/samples/](A5-Huffman/samples/) | 乙提供输入样例，甲、丙补充算法和边界测试数据 |
| [B11-Topo/samples/](B11-Topo/samples/) | 乙提供图输入样例，甲、丙补充性能和环检测用例 |
| [scripts/](scripts/)、[.github/workflows/](.github/workflows/)、根目录构建配置 | 建议甲负责集成与评审，乙协作维护构建，丙协作维护测试流程 |

同一时间同一源码文件由一名主责成员修改；其他成员通过功能分支和 Pull Request 协作。测试目录的维护责任不免除模块作者编写单元测试的责任。公共目录的具体维护安排为工程协作建议，可由小组调整。


## 七、开发环境

| 项目 | 技术选型 |
| --- | --- |
| 编程语言 | C++17 |
| 构建工具 | CMake |
| 版本控制 | Git |
| 协作平台 | GitHub |
| 操作系统 | Windows / macOS / Linux |
| 测试工具 | CTest |
| 持续集成 | GitHub Actions |
| 用户界面 | 控制台 CLI |
| 项目文档 | Markdown |

## 八、编译与运行

需要 CMake 3.16+ 和 C++17 编译器。构建后在根目录运行 `./build/A5-Huffman/a5`，Visual Studio 多配置构建运行 `build/A5-Huffman/Debug/a5.exe`。

### 8.1 编译整个项目

在项目根目录执行：

```bash
cmake -S . -B build
cmake --build build --config Debug
```

### 8.2 运行自动化测试

```bash
ctest --test-dir build -C Debug --output-on-failure
```

## 九、Git 分支管理

| 分支 | 用途 |
| --- | --- |
| `main` | 保存稳定版本及最终交付版本 |
| `develop` | 日常开发集成分支 |
| `feature/a5-core` | A5 核心算法开发 |
| `feature/a5-io` | A5 文件读写与交互开发 |
| `feature/a5-test` | A5 查询更新与测试 |
| `feature/b11-csr` | B11 紧缩邻接表开发 |
| `feature/b11-topo` | B11 拓扑排序与环检测 |
| `feature/b11-benchmark` | B11 性能对比实验 |

原则上不直接向 main 分支提交未测试的代码。

各成员从最新 main 建分支并提交 Pull Request，经组员审查后再合并。上表其他分支是命名示例。

## 十、Git 提交规范

建议使用以下提交类型：

| 类型 | 含义 |
| --- | --- |
| `feat` | 新增功能 |
| `fix` | 修复错误 |
| `docs` | 修改文档 |
| `test` | 新增或修改测试 |
| `refactor` | 重构代码 |
| `perf` | 优化性能 |
| `build` | 修改构建配置 |
| `chore` | 其他工程维护 |

提交示例：

```text
feat(a5): implement Huffman tree
feat(b11): implement CSR graph
fix(a5): fix bit stream padding
test(b11): add cycle detection cases
docs: update project README
build: initialize CMake configuration
```

## 十一、项目开发进度

### 基础工程

- [x] 初始化项目目录结构
- [x] 配置 CMake
- [x] 定义模块接口
- [x] 配置 GitHub Actions
- [x] 建立测试框架

### A5 哈夫曼压缩

- [x] 字节频率统计
- [x] 静态链表哈夫曼树
- [x] 哈夫曼编码表
- [x] 比特流读写
- [x] 文件压缩
- [x] 文件解压
- [x] 三种数据输入方式
- [x] 数据查询与更新
- [x] 控制台界面
- [x] 文本与图像无损压缩测试
- [ ] 性能评估

### B11 拓扑排序

- [ ] 图数据输入
- [ ] CSR 紧缩邻接表
- [ ] Kahn 栈拓扑排序
- [ ] 环检测
- [ ] 拓扑序列合法性检查
- [ ] 控制台界面
- [ ] 边界测试
- [ ] 图存储结构性能对比
- [ ] 可选扩展功能

### 最终交付

- [ ] 功能集成
- [ ] 完整测试
- [ ] 课程设计报告
- [ ] 答辩材料
- [ ] 最终版本提交

---

本项目用于数据结构课程设计、算法学习与团队协作实践。
