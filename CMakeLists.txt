cmake_minimum_required(VERSION 3.20)
project(lr2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lr1_bst INTERFACE)
target_include_directories(lr1_bst INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/BinaryTree/include)

add_library(lr1_seq INTERFACE)
target_include_directories(lr1_seq INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/Sequence/library/include)

add_library(lr2_core INTERFACE)
target_include_directories(lr2_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(lr2_core INTERFACE lr1_bst lr1_seq)

add_executable(lr2_console src/Benchmark.cpp)
target_link_libraries(lr2_console PRIVATE lr2_core)

option(LR2_BUILD_TESTS "Build tests" ON)
if (LR2_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

option(LR2_BUILD_UI "Build Qt UI" OFF)
if (LR2_BUILD_UI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    qt_standard_project_setup()

    qt_add_executable(lr2_ui
        src/main_qt.cpp
        ui/MainWindow.cpp
        ui/PersonTableModel.cpp
    )
    target_include_directories(lr2_ui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/ui
    )
    target_link_libraries(lr2_ui PRIVATE lr2_core Qt6::Widgets)
endif()