cmake_minimum_required(VERSION 3.23)

get_filename_component(SUBPROJECT_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
string(MAKE_C_IDENTIFIER "${SUBPROJECT_NAME}" SUBPROJECT_TARGET)

set(SUBPROJECT_DISPLAY_NAME "${SUBPROJECT_NAME}")
set(_display_name_file "${CMAKE_CURRENT_SOURCE_DIR}/display_name.txt")
if(EXISTS "${_display_name_file}")
    file(READ "${_display_name_file}" _display_name)
    string(STRIP "${_display_name}" _display_name)
    if(NOT _display_name STREQUAL "")
        set(SUBPROJECT_DISPLAY_NAME "${_display_name}")
    endif()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_display_name_file}")
endif()

string(REPLACE "\\" "\\\\" SUBPROJECT_DISPLAY_NAME_C "${SUBPROJECT_DISPLAY_NAME}")
string(REPLACE "\"" "\\\"" SUBPROJECT_DISPLAY_NAME_C "${SUBPROJECT_DISPLAY_NAME_C}")

configure_file(subproject_config.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/subproject_config.h" @ONLY)

ca_add_executable(${SUBPROJECT_TARGET}
    SOURCES
        ${BOOTSTRAP_APP_MAIN}
    DEFINITIONS
        SUBPROJECT_NAME="${SUBPROJECT_NAME}"
    INCLUDE_DIRS
        ${CMAKE_CURRENT_BINARY_DIR}
    DEPS
        basebootstrap_lib
)

packaging_add_application(TARGET ${SUBPROJECT_TARGET} DISPLAY_NAME "${SUBPROJECT_DISPLAY_NAME}")

docs_add_subproject(TARGET ${SUBPROJECT_TARGET} DISPLAY_NAME "${SUBPROJECT_DISPLAY_NAME}")
