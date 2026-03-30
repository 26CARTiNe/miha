cmake_minimum_required(VERSION 3.16)
project(app)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_PREFIX_PATH = "/usr/lib/x86_64-linux-gnu/qt5/lib/cmake")
find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui)

set(SOURCES
    src/Code.cpp
    src/MainWindow.cpp
    src/main.cpp
)

set(HEADERS
    include/Code.hpp
    include/MainWindow.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Widgets
    Qt5::Gui
)
