#[=======================================================================[.rst:
ca_add_interface
----------------

Rules shared by all ``ca_add_*`` functions are in ``clean_architecture``.

.. cmake:command:: ca_add_interface

  ::

    ca_add_interface(<name>
        [HEADERS <files>...] [DEPS <targets>...] [INCLUDE_DIRS <dirs>...])

  Creates an ``INTERFACE`` library for a component that has only headers:
  ports, interfaces, DTO. ``HEADERS`` only show the files in the IDE.
#]=======================================================================]

include_guard(GLOBAL)

include(ca_common)

function(ca_add_interface name)
    cmake_parse_arguments(ARG "" "" "HEADERS;DEPS;INCLUDE_DIRS" ${ARGN})
    _ca_check(ca_add_interface "${name}")

    add_library(${name} INTERFACE)
    if(ARG_HEADERS)
        target_sources(${name} PRIVATE ${ARG_HEADERS})
        target_sources(${name} INTERFACE FILE_SET HEADERS
            BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
            FILES ${ARG_HEADERS})
    endif()
    if(ARG_INCLUDE_DIRS)
        target_include_directories(${name} INTERFACE ${ARG_INCLUDE_DIRS})
    endif()
    target_compile_features(${name} INTERFACE cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} INTERFACE ${ARG_DEPS})
    endif()
endfunction()
