ca_check_path_length()

if(BUILD_DOCS)
    docs_add_target()
    packaging_add_documentation()
endif()
packaging_setup()

help_add_target()
if(BUILD_TESTING)
    add_test(NAME help_project
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target help_project)
    add_subdirectory(cmake/tests)
endif()
