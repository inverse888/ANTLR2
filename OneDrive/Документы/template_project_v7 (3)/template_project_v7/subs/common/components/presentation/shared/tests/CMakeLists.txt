cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_themes
    SOURCES
        tst_themes.cpp
    DEPS
        presentation_themes
        basewindow_lib
)
