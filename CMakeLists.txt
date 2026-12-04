cmake_minimum_required(VERSION 3.16)
project(StudentProjects LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Sql Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Sql Widgets)

add_executable(student_projects main.cpp src/Student.cpp src/Team.cpp src/Project.cpp src/Task.cpp src/System.cpp src/DB.cpp src/MainWindow.cpp)

target_link_libraries(student_projects PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::Widgets)

if(MSVC)
    target_compile_options(student_projects PRIVATE /utf-8)
endif()
