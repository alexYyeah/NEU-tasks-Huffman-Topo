cmake_minimum_required(VERSION 3.16)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(a5 LANGUAGES CXX)
  include(CTest)
endif()
add_library(a5_core STATIC
  src/huffman_tree.cpp
  src/huffman_legacy.cpp
  src/frequency.cpp
  src/codec.cpp
  src/archive_info.cpp
  src/aux_output.cpp
  src/bit_stream.cpp
  src/file_format.cpp
  src/input.cpp
  src/query.cpp
)
target_include_directories(a5_core PUBLIC include)
target_compile_features(a5_core PUBLIC cxx_std_17)
add_executable(a5 src/main.cpp src/ui_main.cpp)
target_link_libraries(a5 PRIVATE a5_core)
if(BUILD_TESTING)
  add_test(NAME a5_startup COMMAND a5)
endif()
