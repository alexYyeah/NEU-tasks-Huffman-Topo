add_library(a5_widgets STATIC window.cpp tree_view.cpp)
target_link_libraries(a5_widgets PUBLIC a5_core Qt6::Widgets Qt6::Svg)
target_include_directories(a5_widgets PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
add_executable(a5_gui WIN32 MACOSX_BUNDLE main.cpp)
target_link_libraries(a5_gui PRIVATE a5_widgets)
set_target_properties(a5_gui PROPERTIES
  MACOSX_BUNDLE_BUNDLE_NAME "哈夫曼编码"
  MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.alexYyeah.a5gui"
)
if(BUILD_TESTING)
  find_package(Qt6 REQUIRED COMPONENTS Test)
  add_executable(test_gui ../tests/test_gui.cpp)
  target_link_libraries(test_gui PRIVATE a5_widgets Qt6::Test)
  add_test(NAME a5_gui COMMAND test_gui -platform offscreen)
  set_tests_properties(a5_gui PROPERTIES TIMEOUT 30)
endif()
