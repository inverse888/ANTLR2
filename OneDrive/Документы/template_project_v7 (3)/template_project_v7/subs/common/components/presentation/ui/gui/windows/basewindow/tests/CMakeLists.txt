cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_base_window
    SOURCES
        tst_base_window.cpp
    DEPS
        basewindow_lib
)
