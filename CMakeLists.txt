cmake_minimum_required(VERSION 3.16)
project(qt-camera-viewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)
find_package(OpenCV REQUIRED COMPONENTS core imgproc videoio)
enable_testing()

# Everything except the UI, so it can be used without a window.
add_library(core
    src/CameraWorker.h src/CameraWorker.cpp
    src/Inspector.h src/Inspector.cpp
    src/ImageConvert.h src/ImageConvert.cpp
    src/InspectionController.h src/InspectionController.cpp
    src/Log.h src/Log.cpp)
target_include_directories(core PUBLIC src)
target_link_libraries(core PUBLIC Qt6::Gui ${OpenCV_LIBS})
target_include_directories(core PUBLIC ${OpenCV_INCLUDE_DIRS})

add_executable(viewer src/main.cpp src/MainWindow.h src/MainWindow.cpp)
target_link_libraries(viewer PRIVATE core Qt6::Widgets)
target_compile_definitions(viewer PRIVATE SAMPLES_DIR="${CMAKE_SOURCE_DIR}/samples")

add_executable(test_inspector tests/test_inspector.cpp)
target_link_libraries(test_inspector PRIVATE core Qt6::Test)
add_test(NAME inspector COMMAND test_inspector)

# Generates the simulated scan video: ./build/make_scan samples/scan.avi
add_executable(make_scan tools/make_scan.cpp)
target_link_libraries(make_scan PRIVATE ${OpenCV_LIBS})
target_include_directories(make_scan PRIVATE ${OpenCV_INCLUDE_DIRS})
