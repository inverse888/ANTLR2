cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_use_cases
    SOURCES
        tst_use_cases.cpp
    DEPS
        application_usecases
)
