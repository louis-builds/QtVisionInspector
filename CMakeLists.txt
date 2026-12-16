cmake_minimum_required(VERSION 3.16)
project(qt-camera-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)
find_package(OpenCV REQUIRED COMPONENTS core imgproc videoio)
enable_testing()

# Shared by the app and the tests.
add_library(core
    src/FrameSource.h src/FrameSource.cpp
    src/CameraWorker.h src/CameraWorker.cpp
    src/Inspector.h src/Inspector.cpp
    src/ImageConvert.h src/ImageConvert.cpp)
target_include_directories(core PUBLIC src)
target_link_libraries(core PUBLIC Qt6::Gui ${OpenCV_LIBS})
target_include_directories(core PUBLIC ${OpenCV_INCLUDE_DIRS})

add_executable(viewer src/main.cpp src/MainWindow.h src/MainWindow.cpp)
target_link_libraries(viewer PRIVATE core Qt6::Widgets)
target_compile_definitions(viewer PRIVATE SAMPLES_DIR="${CMAKE_SOURCE_DIR}/samples")

add_executable(test_framesource tests/test_framesource.cpp)
target_link_libraries(test_framesource PRIVATE core Qt6::Test)
add_test(NAME framesource COMMAND test_framesource)

# Generates the simulated scan video: ./build/make_scan samples/scan.avi
add_executable(make_scan tools/make_scan.cpp)
target_link_libraries(make_scan PRIVATE ${OpenCV_LIBS})
target_include_directories(make_scan PRIVATE ${OpenCV_INCLUDE_DIRS})
