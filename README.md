# NEU-tasks-Huffman-Topo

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
│   │   ├── huffman_tree.h
│   │   ├── frequency.h
│   │   ├── codec.h
│   │   ├── bit_stream.h
│   │   ├── file_format.h
│   │   ├── input.h
│   │   └── query.h
│   ├── src/
│   │   ├── main.cpp
│   │   ├── huffman_tree.cpp
│   │   ├── frequency.cpp
│   │   ├── codec.cpp
│   │   ├── bit_stream.cpp
│   │   ├── file_format.cpp
│   │   ├── input.cpp
│   │   ├── query.cpp
│   │   └── ui_main.cpp
│   ├── tests/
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
