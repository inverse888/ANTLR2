cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_base_bootstrap
    SOURCES
        tst_base_bootstrap.cpp
    DEPS
        basebootstrap_lib
)
