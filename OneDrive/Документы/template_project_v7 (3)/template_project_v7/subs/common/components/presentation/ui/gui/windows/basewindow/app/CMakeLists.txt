cmake_minimum_required(VERSION 3.23)

ca_add_executable(basewindow_app
    SOURCES
        main.cpp
    DEPS
        basewindow_lib
)

scan_current_dir()
