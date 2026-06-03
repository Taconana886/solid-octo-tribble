cmake_minimum_required(VERSION 3.10)
project(ArmorLightBar)

set(CMAKE_CXX_STANDARD 11)

# 下面这两句是关键，只能写在这里
set(OpenCV_DIR "C:/opencv_4.5.5/install")
find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})
add_executable(ArmorLightBar main.cpp)
target_link_libraries(ArmorLightBar ${OpenCV_LIBS})