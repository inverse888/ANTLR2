cmake_minimum_required(VERSION 3.23)

ca_add_interface(application_ports
    HEADERS
        i_person_storage_port.h
    DEPS
        application_dto
)

scan_current_dir()
