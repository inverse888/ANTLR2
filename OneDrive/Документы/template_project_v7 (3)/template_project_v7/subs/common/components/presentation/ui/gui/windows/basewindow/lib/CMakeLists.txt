cmake_minimum_required(VERSION 3.23)

ca_add_library(basewindow_lib
    SOURCES
        base_window.cpp
    HEADERS
        base_window.h
    UI
        base_window.ui
    DEPS
        QtLib
)

scan_current_dir()
