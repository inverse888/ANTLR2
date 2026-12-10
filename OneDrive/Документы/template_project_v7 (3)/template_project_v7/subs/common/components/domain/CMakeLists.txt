cmake_minimum_required(VERSION 3.23)

ca_add_library(domain
    SOURCES
        person.cpp
    HEADERS
        person.h
)

scan_current_dir()
