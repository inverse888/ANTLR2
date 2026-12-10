#[=======================================================================[.rst:
ca_add_test
-----------

Rules shared by all ``ca_add_*`` functions are in ``clean_architecture``.

.. cmake:command:: ca_add_test

  ::

    ca_add_test(<name>
        SOURCES <files>... [HEADERS <files>...]
        [DEPS <targets>...] [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates a test executable, links ``QtLibTest`` and the ``DEPS`` to it,
  switches ``AUTOMOC`` on and registers it for ``ctest`` under the same name.
#]=======================================================================]

include_guard(GLOBAL)

include(ca_common)

function(ca_add_test name)
    cmake_parse_arguments(ARG "" ""
        "SOURCES;HEADERS;DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_test "${name}")
    if(NOT ARG_SOURCES)
        message(FATAL_ERROR "ca_add_test(${name}): SOURCES is required")
    endif()

    add_executable(${name} ${ARG_HEADERS} ${ARG_SOURCES})
    if(ARG_INCLUDE_DIRS)
        target_include_directories(${name} PRIVATE ${ARG_INCLUDE_DIRS})
    endif()
    target_compile_features(${name} PRIVATE cxx_std_17)
    target_link_libraries(${name} PRIVATE ${ARG_DEPS} QtLibTest)
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    set_property(TARGET ${name} PROPERTY AUTOMOC ON)
    add_test(NAME ${name} COMMAND ${name})
    _ca_track_path(${name})
endfunction()
