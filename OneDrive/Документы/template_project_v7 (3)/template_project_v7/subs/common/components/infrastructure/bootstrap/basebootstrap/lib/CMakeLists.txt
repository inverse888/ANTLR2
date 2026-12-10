cmake_minimum_required(VERSION 3.23)

ca_add_library(basebootstrap_lib
    SOURCES
        base_bootstrap.cpp
    HEADERS
        base_bootstrap.h
    DEPS
        basecomposition_lib
        presentation_themes
        QtLib
)

scan_current_dir()
