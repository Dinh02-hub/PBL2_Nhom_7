cmake_minimum_required(VERSION 3.19)
project(Common LANGUAGES CXX)

add_library(common_lib STATIC
    src/CaLam.cpp
    src/DataLoader.cpp
    src/NhanVien.cpp
    src/MonAn.cpp
    src/QuanLyNhanVien.cpp
    src/QuanLyMonAn.cpp
)

target_compile_features(common_lib PUBLIC cxx_std_17)

# Include directories
target_include_directories(common_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Tìm package Qt6
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Gui)

# Link libraries
target_link_libraries(common_lib PUBLIC
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
)
