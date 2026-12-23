cmake_minimum_required(VERSION 3.16)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(a5 LANGUAGES CXX)
  include(CTest)
  set(CMAKE_CXX_EXTENSIONS OFF)
endif()
if(MSVC)
  add_compile_options(/utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()
add_library(a5_core STATIC
  src/huffman.cpp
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
  foreach(name input read_file tree format codec)
    add_executable(test_${name} tests/test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE a5_core)
    if(MSVC)
      target_compile_options(test_${name} PRIVATE /UNDEBUG)
    else()
      target_compile_options(test_${name} PRIVATE -UNDEBUG)
    endif()
    add_test(NAME a5_${name} COMMAND test_${name})
  endforeach()
  add_test(NAME a5_menu COMMAND ${CMAKE_COMMAND}
    -DAPP=$<TARGET_FILE:a5> -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu.cmake)
  set_tests_properties(a5_menu PROPERTIES TIMEOUT 30)
endif()

option(A5_BUILD_GUI "Build the Qt 6 Huffman desktop application" OFF)
if(A5_BUILD_GUI)
  find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)
  add_subdirectory(gui)
endif()
