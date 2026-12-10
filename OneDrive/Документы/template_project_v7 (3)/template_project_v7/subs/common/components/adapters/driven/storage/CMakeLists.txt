cmake_minimum_required(VERSION 3.23)

ca_add_library(storage_adapters
    SOURCES
        io_file_adapter.cpp
    HEADERS
        io_file_adapter.h
    DEPS
        application_ports
    PRIVATE_DEPS
        QtLib
)

scan_current_dir()
