cmake_minimum_required(VERSION 3.23)

ca_add_test(tst_io_file_adapter
    SOURCES
        tst_io_file_adapter.cpp
    DEPS
        storage_adapters
)
