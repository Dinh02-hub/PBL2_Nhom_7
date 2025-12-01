cmake_minimum_required(VERSION 3.19)
project(QuanLy VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type")

find_package(Qt6 REQUIRED COMPONENTS Charts Widgets)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts)
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()



set(SOURCES
    main.cpp
    src/mainwindow.cpp
    src/ChartPage.cpp
    src/EmployeeDialog.cpp
    src/FoodPage.cpp
    src/IntroducePage.cpp
    src/RevenuePage.cpp
    src/StaffPage.cpp
    src/FoodDialog.cpp
)

set(HEADERS
    include/mainwindow.h
    include/ChartPage.h
    include/EmployeeDialog.h
    include/FoodPage.h
    include/IntroducePage.h
    include/RevenuePage.h
    include/StaffPage.h
    include/FoodDialog.h
)


set(FORMS
    src/mainwindow.ui
)

qt_add_executable(QuanLy
    main.cpp
    ${SOURCES}
    ${HEADERS}
    ${FORMS}
    include/LichSuLoader.h
    src/LichSuLoader.cpp
    src/LichSuCL.cpp
    include/LichSuCL.h
    src/QuanLyLichSu.cpp
    include/QuanLyLichSu.h
    src/HoaDonDetailDialog.cpp
    include/HoaDonDetailDialog.h
)

target_link_libraries(QuanLy PRIVATE
    Qt6::Widgets
    Qt6::Charts
)

# Sau khi tạo target QuanLy, thêm include path an toàn
if(EXISTS "${CMAKE_SOURCE_DIR}/common/include")
    # Khi build từ root PBL2
    target_include_directories(QuanLy PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/common/include
    )
else()
    # Khi mở riêng QuanLy
    target_include_directories(QuanLy PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../DatHang/include
    )
endif()

qt_add_resources(QuanLy
    PREFIX "/"
    FILES
        "icons/galery/24x24/home.png"
        "icons/galery/24x24/home_white.png"
        "icons/galery/24x24/menu.png"
        "icons/galery/24x24/search.png"
        "icons/galery/24x24/staff.png"
        "icons/galery/24x24/staff_white.png"
        "icons/galery/24x24/food.png"
        "icons/galery/24x24/food_white.png"
        "icons/galery/24x24/trend.png"
        "icons/galery/24x24/trend_white.png"
        "icons/galery/24x24/calendar.png"
        "icons/galery/24x24/settings.png"
        "icons/galery/24x24/other.png"
        "icons/galery/24x24/create.png"
        "icons/galery/24x24/monitor.png"
        "icons/galery/24x24/edit.png"
        "icons/galery/24x24/delete.png"
        "icons/galery/24x24/detail.png"
        "icons/galery/24x24/print.png"
        "icons/galery/24x24/chart.png"

        "icons/galery/24x24@2/home.png"
        "icons/galery/24x24@2/home_white.png"
        "icons/galery/24x24@2/menu.png"
        "icons/galery/24x24@2/search.png"
        "icons/galery/24x24@2/staff.png"
        "icons/galery/24x24@2/staff_white.png"
        "icons/galery/24x24@2/food.png"
        "icons/galery/24x24@2/food_white.png"
        "icons/galery/24x24@2/trend.png"
        "icons/galery/24x24@2/trend_white.png"
        "icons/galery/24x24@2/calendar.png"
        "icons/galery/24x24@2/settings.png"
        "icons/galery/24x24@2/other.png"
        "icons/galery/24x24@2/create.png"
        "icons/galery/24x24@2/monitor.png"
        "icons/galery/24x24@2/edit.png"
        "icons/galery/24x24@2/delete.png"
        "icons/galery/24x24@2/detail.png"
        "icons/galery/24x24@2/print.png"

        "icons/galery/24x24@3/home.png"
        "icons/galery/24x24@3/menu.png"
        "icons/galery/24x24@3/search.png"
        "icons/galery/24x24@3/staff.png"
        "icons/galery/24x24@3/food.png"
        "icons/galery/24x24@3/trend.png"
        "icons/galery/24x24@3/calendar.png"
        "icons/galery/24x24@3/settings.png"
        "icons/galery/24x24@3/edit.png"
        "icons/galery/24x24@3/delete.png"

        "images/anhintro.jpg"
        "images/anhintro1.jpg"
        "images/anhintro2.jpg"
        "images/anhintro3.jpg"
        "images/anhintro4.jpg"
)

source_group("Source Files" FILES ${SOURCES})
source_group("Header Files" FILES ${HEADERS})
source_group("Forms" FILES ${FORMS})

file(GLOB_RECURSE DATA_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/../common/Data/*.txt"
    "${CMAKE_CURRENT_SOURCE_DIR}/../common/Data/*.csv"
    "${CMAKE_CURRENT_SOURCE_DIR}/../common/Data/*.bak"
)

source_group("Data Files" FILES ${DATA_FILES})
target_sources(QuanLy PRIVATE ${DATA_FILES})

# Sau khi build xong, copy thư mục Data từ common sang thư mục build
add_custom_command(TARGET QuanLy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:QuanLy>/Data"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/../common/Data"
        "$<TARGET_FILE_DIR:QuanLy>/Data"
    COMMENT "Copying data files from common/Data..."
)

target_link_libraries(QuanLy PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
)

set_target_properties(QuanLy PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.QuanLy
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    WIN32_EXECUTABLE TRUE
)

# Nếu build từ root PBL2, sẽ có target common_lib
if(TARGET common_lib)
    target_link_libraries(QuanLy PRIVATE common_lib)
else()
    add_library(common_lib STATIC
        # SRC
        ../common/src/BaseMainWindow.cpp
        ../common/src/CaLam.cpp
        ../common/src/DataLoader.cpp
        ../common/src/FileManagerHoaDon.cpp
        ../common/src/HamHoTro.cpp
        ../common/src/HoaDon.cpp
        ../common/src/ImageLoader.cpp
        ../common/src/MonAn.cpp
        ../common/src/QuanLyMonAn.cpp
        ../common/src/NhanVien.cpp
        ../common/src/QuanLyNhanVien.cpp
        ../common/src/QL_DSHoaDon.cpp
        ../common/src/TienTrongKet.cpp
        ../common/src/HoaDonPage.cpp
        ../common/src/HoaDonDialog.cpp

        # INCLUDE
        ../common/include/BaseMainWindow.h
        ../common/include/CaLam.h
        ../common/include/DataLoader.h
        ../common/include/FileManagerHoaDon.h
        ../common/include/HamHoTro.h
        ../common/include/HoaDon.h
        ../common/include/MyHashTable.h
        ../common/include/ImageLoader.h
        ../common/include/MonAn.h
        ../common/include/QuanLyMonAn.h
        ../common/include/NhanVien.h
        ../common/include/QuanLyNhanVien.h
        ../common/include/QL_DSHoaDon.h
        ../common/include/TienTrongKet.h
        ../common/include/MyVector.h
        ../common/include/HoaDonPage.h
        ../common/include/HoaDonDialog.h
    )

    target_include_directories(common_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/include
    )

    target_link_libraries(common_lib PUBLIC
        Qt6::Core
        Qt6::Widgets
        Qt6::Gui
    )

    target_link_libraries(QuanLy PRIVATE common_lib)
endif()
