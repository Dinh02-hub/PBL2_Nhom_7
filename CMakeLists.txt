cmake_minimum_required(VERSION 3.19)
project(PBL2 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# THÊM: Đảm bảo build common trước và truyền đúng biến
add_subdirectory(common)
add_subdirectory(QuanLy)

