cmake_minimum_required(VERSION 3.16)
project(CImageProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")


set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/ImageProcessor.cpp
)

set(HEADERS
    src/MainWindow.hpp
    src/ImageProcessor.hpp
)

qt6_wrap_cpp(HEADERS_MOC ${HEADERS})

add_executable(CImageProject ${SOURCES} ${HEADERS} ${HEADERS_MOC})

target_link_libraries(CImageProject Qt6::Widgets Qt6::Core Qt6::Gui)