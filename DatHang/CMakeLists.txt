cmake_minimum_required(VERSION 3.19)
project(DatHang VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()

set(SOURCES
    main.cpp
    src/mainwindow.cpp
)

set(HEADERS
    include/mainwindow.h
)

set(FORMS
    src/mainwindow.ui
)

qt_add_executable(DatHang
    ${SOURCES}
    ${HEADERS}
    ${FORMS}
    include/LoginPage.h
    src/LoginPage.cpp
    include/ThucDonPage.h
    include/GioHangPage.h
    include/ChotCaPage.h
    src/GioHangPage.cpp
    src/ChotCaPage.cpp
    src/ThucDonPage.cpp
    include/TheMonAn.h
    src/TheMonAn.cpp
    include/DanhMucWidget.h
    src/DanhMucWidget.cpp
    include/DanhMucMenu.h
    src/DanhMucMenu.cpp

)

target_link_libraries(DatHang PRIVATE Qt6::Widgets)

if(EXISTS "${CMAKE_SOURCE_DIR}/common/include")
    target_include_directories(DatHang PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/common/include
    )
else()
    # Khi mở riêng DatHang
    target_include_directories(DatHang PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/include
        ${CMAKE_CURRENT_BINARY_DIR}
    )
endif()

qt_add_resources(DatHang
    PREFIX "/"
    FILES
        "icons/galery/24x24/search.png"
        "icons/galery/24x24/food.png"
        "icons/galery/24x24/food_white.png"
        "icons/galery/24x24/calendar.png"
        "icons/galery/24x24/edit.png"
        "icons/galery/24x24/delete.png"
        "icons/galery/24x24/shopping_cart_0.png"
        "icons/galery/24x24/shopping_cart_1.png"
        "icons/galery/24x24/shopping_cart_2.png"
        "icons/galery/24x24/i_rest.png"
        "icons/galery/24x24/detail.png"
        "icons/galery/24x24/print.png"

        "icons/galery/24x24@2/search.png"
        "icons/galery/24x24@2/food_white.png"
        "icons/galery/24x24@2/calendar.png"
        "icons/galery/24x24@2/edit.png"
        "icons/galery/24x24@2/delete.png"
        "icons/galery/24x24@2/shopping_cart_0.png"
        "icons/galery/24x24@2/shopping_cart_1.png"
        "icons/galery/24x24@2/shopping_cart_2.png"
        "icons/galery/24x24@2/i_rest.png"
        "icons/galery/24x24@2/detail.png"
        "icons/galery/24x24@2/print.png"
        "icons/galery/24x24@2/eye_close.png"
        "icons/galery/24x24@2/eye_open.png"

        "icons/galery/24x24@3/food.png"
        "icons/galery/24x24@3/trend.png"
        "icons/galery/24x24@3/calendar.png"
        "icons/galery/24x24@3/edit.png"
        "icons/galery/24x24@3/delete.png"

        "images/chuong_trinh_1.png"
        "images/chuong_trinh_2.png"
        "images/chuong_trinh_3.png"
        "images/chuong_trinh_4.png"
        "images/chuong_trinh_5.jpg"
        "images/chuong_trinh_6.jpg"
        "images/banh_trung.jpg"
        "images/cheese_spaghetti.jpg"
        "images/coca_cola.jpg"
        "images/ga_ran.png"
        "images/salad.jpg"
        "images/kem_chocolate.jpg"
        "images/login.png"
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
target_sources(DatHang PRIVATE ${DATA_FILES})

add_custom_command(TARGET DatHang POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DatHang>/Data"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/../common/Data"
        "$<TARGET_FILE_DIR:DatHang>/Data"
    COMMENT "Copying data files from common/Data..."
)

if(TARGET common_lib)
    target_link_libraries(DatHang PRIVATE common_lib)
else()
    add_library(common_lib STATIC
    # SRC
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
    ../common/src/HoaDonDialog.cpp
    ../common/src/HoaDonPage.cpp
    ../common/src/BaseMainWindow.cpp

    # INCLUDE
    ../common/include/CaLam.h
    ../common/include/DataLoader.h
    ../common/include/FileManagerHoaDon.h
    ../common/include/HamHoTro.h
    ../common/include/HoaDon.h
    ../common/include/MyHashTable.h
    ../common/include/ImageLoader.h
    ../common/include/LinearSearch.h
    ../common/include/MonAn.h
    ../common/include/QuanLyMonAn.h
    ../common/include/NhanVien.h
    ../common/include/QuanLyNhanVien.h
    ../common/include/QL_DSHoaDon.h
    ../common/include/TienTrongKet.h
    ../common/include/MyVector.h
    ../common/include/HoaDonDialog.h
    ../common/include/HoaDonPage.h
    ../common/include/BaseMainWindow.h
    )

    target_include_directories(common_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../common/include
    )

    target_link_libraries(common_lib PUBLIC
        Qt6::Core
        Qt6::Widgets
        Qt6::Gui
    )

    target_link_libraries(DatHang PRIVATE common_lib)
endif()

set_target_properties(DatHang PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.DatHang
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    WIN32_EXECUTABLE TRUE
)
