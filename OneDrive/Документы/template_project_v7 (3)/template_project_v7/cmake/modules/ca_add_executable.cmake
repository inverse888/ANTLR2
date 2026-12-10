#[=======================================================================[.rst:
ca_add_executable
-----------------

Rules shared by all ``ca_add_*`` functions are in ``clean_architecture``.

.. cmake:command:: ca_add_executable

  ::

    ca_add_executable(<name> [WIN32]
        [SOURCES <files>...] [HEADERS <files>...]
        [UI <files>...] [RESOURCES <files>...]
        [DEPS <targets>...] [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates an executable. Everything is linked and included ``PRIVATE``.
#]=======================================================================]

include_guard(GLOBAL)

include(ca_common)

function(ca_add_executable name)
    cmake_parse_arguments(ARG "WIN32" ""
        "SOURCES;HEADERS;UI;RESOURCES;DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_executable "${name}")

    set(_files ${ARG_HEADERS} ${ARG_SOURCES} ${ARG_UI} ${ARG_RESOURCES})
    if(NOT _files)
        message(FATAL_ERROR "ca_add_executable(${name}): no files")
    endif()

    if(ARG_WIN32)
        add_executable(${name} WIN32 ${_files})
    else()
        add_executable(${name} ${_files})
    endif()
    if(ARG_INCLUDE_DIRS)
        target_include_directories(${name} PRIVATE ${ARG_INCLUDE_DIRS})
    endif()
    target_compile_features(${name} PRIVATE cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} PRIVATE ${ARG_DEPS})
    endif()
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    _ca_apply_qt_tools(${name})
    _ca_track_path(${name})
endfunction()
