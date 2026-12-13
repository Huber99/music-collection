cmake_minimum_required(VERSION 3.16)
project(MusicCollection VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
qt_standard_project_setup()

qt_add_executable(MusicCollection
    src/main.cpp
    src/mainwindow.cpp src/mainwindow.h
    src/trackmodel.cpp src/trackmodel.h
    src/trackdialog.cpp src/trackdialog.h
    src/trackdelegate.cpp src/trackdelegate.h
    src/database.cpp src/database.h
    src/exporter.cpp src/exporter.h
    src/worker.cpp src/worker.h
    resources/icons.qrc
)

target_link_libraries(MusicCollection PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# Для Linux/Windows дистрибутива (этап 6)
install(TARGETS MusicCollection
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)