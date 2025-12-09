cmake_minimum_required(VERSION 3.16)

project(PendulumSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(SRC_FILES
    src/main.cpp
    src/pendulumwidget.cpp
    src/pendulumview.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(pendulum
        MANUAL_FINALIZATION
        ${SRC_FILES}
    )
    qt_finalize_executable(pendulum)
else()
    add_executable(pendulum
        ${SRC_FILES}
    )
endif()

target_include_directories(pendulum PRIVATE src)
target_link_libraries(pendulum PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
