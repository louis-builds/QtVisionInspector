cmake_minimum_required(VERSION 3.16)
project(qt-camera-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)
enable_testing()

# Shared by the app and the tests.
add_library(core src/FrameSource.h src/FrameSource.cpp)
target_include_directories(core PUBLIC src)
target_link_libraries(core PUBLIC Qt6::Gui)

add_executable(viewer src/main.cpp)
target_link_libraries(viewer PRIVATE core Qt6::Widgets)

add_executable(test_framesource tests/test_framesource.cpp)
target_link_libraries(test_framesource PRIVATE core Qt6::Test)
add_test(NAME framesource COMMAND test_framesource)
