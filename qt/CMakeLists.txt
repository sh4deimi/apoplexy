# SPDX-License-Identifier: GPL-3.0-or-later
cmake_minimum_required(VERSION 3.16)

project(apoplexy-qt VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

include(CTest)

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets)

add_library(apoplexy-qt-level
    src/leveldocument.cpp
    src/leveldocument.h
)
target_include_directories(apoplexy-qt-level
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(apoplexy-qt-level PUBLIC Qt6::Core)
target_compile_options(apoplexy-qt-level PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
)

qt_add_executable(apoplexy-qt
    src/main.cpp
    src/leveldocument.h
    src/mainwindow.cpp
    src/mainwindow.h
    src/roomtileview.cpp
    src/roomtileview.h
    src/roomtilemodel.cpp
    src/roomtilemodel.h
)

target_link_libraries(apoplexy-qt PRIVATE apoplexy-qt-level Qt6::Widgets)

target_compile_options(apoplexy-qt PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
)

if(BUILD_TESTING)
    add_executable(test-leveldocument tests/test_leveldocument.cpp)
    target_link_libraries(test-leveldocument PRIVATE apoplexy-qt-level)
    add_test(NAME leveldocument COMMAND test-leveldocument)

    add_executable(test-roomtileview
        tests/test_roomtileview.cpp
        src/roomtileview.cpp
        src/roomtileview.h
    )
    target_link_libraries(test-roomtileview
        PRIVATE apoplexy-qt-level Qt6::Widgets
    )
    add_test(NAME roomtileview COMMAND test-roomtileview)
    set_tests_properties(roomtileview PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
    )

    add_executable(test-mainwindow
        tests/test_mainwindow.cpp
        src/mainwindow.cpp
        src/mainwindow.h
        src/roomtileview.cpp
        src/roomtileview.h
        src/roomtilemodel.cpp
        src/roomtilemodel.h
    )
    target_link_libraries(test-mainwindow
        PRIVATE apoplexy-qt-level Qt6::Widgets
    )
    add_test(NAME mainwindow-game-selection COMMAND test-mainwindow)
    set_tests_properties(mainwindow-game-selection PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
endif()
