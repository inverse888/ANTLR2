cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_base_composition
    SOURCES
        tst_base_composition.cpp
    DEPS
        basecomposition_lib
)
