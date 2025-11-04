cmake_minimum_required(VERSION 3.5)
project(Assignment2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(assignment2
    main.cpp
    core/task.cpp
    core/task_factory.cpp
    core/task_manager.cpp
    core/notification_manager.cpp
    ui/console_task_view.cpp
)
