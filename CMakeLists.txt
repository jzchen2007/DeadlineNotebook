cmake_minimum_required(VERSION 3.16)
project(DeadlineNotebook)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt6_add_executable(DeadlineNotebook
    main.cpp
    mainwindow.cpp
    mainwindow.h
    deadline_manager.cpp
    deadline_manager.h
    edit_deadline_dialog.cpp
    edit_deadline_dialog.h
)

# 关键修改：使用关键字语法
target_link_libraries(DeadlineNotebook PRIVATE Qt6::Core Qt6::Widgets)