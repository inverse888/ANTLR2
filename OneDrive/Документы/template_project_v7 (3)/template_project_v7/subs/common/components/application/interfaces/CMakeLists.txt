cmake_minimum_required(VERSION 3.23)

ca_add_interface(application_interfaces
    HEADERS
        i_create_person_data_use_case.h
        i_delete_person_data_use_case.h
        i_read_person_data_use_case.h
        i_update_person_data_use_case.h
    DEPS
        application_dto
)

scan_current_dir()
