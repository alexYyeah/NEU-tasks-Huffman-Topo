cmake_minimum_required(VERSION 3.16)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(b11 LANGUAGES CXX)
  include(CTest)
endif()
add_library(b11_core STATIC
  src/csr_graph.cpp
  src/topo_sort.cpp
  src/cycle_detection.cpp
  src/graph_input.cpp
  src/graph_update.cpp
)
target_include_directories(b11_core PUBLIC include)
target_compile_features(b11_core PUBLIC cxx_std_17)
add_executable(b11 src/main.cpp src/ui_main.cpp)
target_link_libraries(b11 PRIVATE b11_core)
if(BUILD_TESTING)
  add_test(NAME b11_startup COMMAND b11)
endif()
