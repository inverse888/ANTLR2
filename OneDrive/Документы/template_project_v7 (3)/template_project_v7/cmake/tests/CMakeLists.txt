cmake_minimum_required(VERSION 3.23)

add_test(NAME scan_current_dir
    COMMAND ${CMAKE_COMMAND}
        -DMODULE_DIR=${PROJECT_SOURCE_DIR}/cmake/modules
        -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/scan_current_dir
        -DGENERATOR=${CMAKE_GENERATOR}
        -P ${CMAKE_CURRENT_SOURCE_DIR}/scan_current_dir_test.cmake
)
