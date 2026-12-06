cmake_minimum_required(VERSION 3.16)
project(StudentProjects LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_APP "Build the Qt application" ON)
option(BUILD_TESTING "Build Google Test tests" OFF)
option(BUILD_DB_TESTS "Build SQLite integration tests" ${BUILD_APP})

if(BUILD_APP)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Sql Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Sql Widgets)

    add_executable(student_projects main.cpp src/Student.cpp src/Team.cpp src/Project.cpp src/Task.cpp src/System.cpp src/DB.cpp src/MainWindow.cpp)

    target_link_libraries(student_projects PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::Widgets)

    if(MSVC)
        target_compile_options(student_projects PRIVATE /utf-8)
    endif()
endif()

if(BUILD_TESTING)
    enable_testing()
    include(FetchContent)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
        GIT_SHALLOW TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(student_projects_tests tests/StudentTests.cpp tests/TeamTests.cpp tests/ProjectTests.cpp tests/TaskTests.cpp tests/SystemTests.cpp src/Student.cpp src/Team.cpp src/Project.cpp src/Task.cpp src/System.cpp)
    target_include_directories(student_projects_tests PRIVATE src)
    target_link_libraries(student_projects_tests PRIVATE GTest::gtest_main)

    if(MSVC)
        target_compile_options(student_projects_tests PRIVATE /utf-8)
    endif()

    include(GoogleTest)
    gtest_discover_tests(student_projects_tests)

    if(BUILD_DB_TESTS)
        find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Sql)
        find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Sql)

        add_executable(student_projects_db_tests tests/DBTests.cpp src/DB.cpp src/Student.cpp src/Team.cpp src/Project.cpp src/Task.cpp src/System.cpp)
        target_include_directories(student_projects_db_tests PRIVATE src)
        target_link_libraries(student_projects_db_tests PRIVATE GTest::gtest Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Sql)

        if(MSVC)
            target_compile_options(student_projects_db_tests PRIVATE /utf-8)
        endif()

        add_test(NAME DBTests COMMAND student_projects_db_tests)
    endif()
endif()
