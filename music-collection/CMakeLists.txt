cmake_minimum_required(VERSION 3.16)
project(MusicCollection VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Network)

qt_add_executable(MusicCollection
    src/main.cpp
    src/logger.cpp src/logger.h
    src/database.cpp src/database.h
    src/trackmodel.cpp src/trackmodel.h
    src/trackdelegate.cpp src/trackdelegate.h
    src/trackdialog.cpp src/trackdialog.h
    src/mainwindow.cpp src/mainwindow.h
    src/statswidget.cpp src/statswidget.h
    src/notification.cpp src/notification.h
    src/digitfilter.cpp src/digitfilter.h
    src/hotkeyfilter.cpp src/hotkeyfilter.h
    src/exporter.cpp src/exporter.h
    src/importworker.cpp src/importworker.h
    src/udpsync.cpp src/udpsync.h
    src/apiclient.cpp src/apiclient.h
    src/platform.cpp src/platform.h
    resources/icons.qrc
)

target_link_libraries(MusicCollection PRIVATE
    Qt6::Widgets Qt6::Sql Qt6::Network)

# ЛР18: платформенные различия в сборке
if(WIN32)
    target_compile_definitions(MusicCollection PRIVATE PLATFORM_WIN)
endif()
if(UNIX AND NOT APPLE)
    target_compile_definitions(MusicCollection PRIVATE PLATFORM_LINUX)
    target_link_libraries(MusicCollection PRIVATE ${CMAKE_DL_LIBS})
endif()
if(APPLE)
    target_compile_definitions(MusicCollection PRIVATE PLATFORM_MAC)
endif()

install(TARGETS MusicCollection RUNTIME DESTINATION bin)