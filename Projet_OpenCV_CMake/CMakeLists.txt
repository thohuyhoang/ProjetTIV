cmake_minimum_required(VERSION 3.14)
project(Projet_OpenCV_CMake)


set(CMAKE_CXX_STANDARD 17)

set(OpenCV_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../build")
find_package(OpenCV REQUIRED)

include_directories(include ${OpenCV_INCLUDE_DIRS})


add_executable(Projet_OpenCV_CMake
        src/main_test_opencv.cpp
        src/traitement_imagettes.cpp
        src/test_qlzm/main_qlzm.cpp
        src/test_qlzm/QLZM.cpp
        src/test_qlzm/lib_cvip/Image.cpp
        include/traitement_imagettes.h
)

target_link_libraries(Projet_OpenCV_CMake ${OpenCV_LIBS})