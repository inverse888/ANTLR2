cmake_minimum_required(VERSION 3.23)

ca_add_library(application_usecases
    SOURCES
        person_input.cpp
        create_person_data_use_case.cpp
        read_person_data_use_case.cpp
        update_person_data_use_case.cpp
        delete_person_data_use_case.cpp
    HEADERS
        person_input.h
        create_person_data_use_case.h
        read_person_data_use_case.h
        update_person_data_use_case.h
        delete_person_data_use_case.h
    DEPS
        application_interfaces
        application_ports
        domain
)

scan_current_dir()
