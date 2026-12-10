#[=======================================================================[.rst:
ca_add_library
--------------

Rules shared by all ``ca_add_*`` functions are in ``clean_architecture``.

.. cmake:command:: ca_add_library

  ::

    ca_add_library(<name> [STATIC|SHARED|OBJECT]
        [SOURCES <files>...] [HEADERS <files>...]
        [UI <files>...] [RESOURCES <files>...]
        [DEPS <targets>...] [PRIVATE_DEPS <targets>...]
        [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates a library (``STATIC`` by default). ``DEPS`` are linked ``PUBLIC``,
  ``PRIVATE_DEPS`` ``PRIVATE``, ``DEFINITIONS`` are ``PRIVATE``.
  ``INCLUDE_DIRS`` (for generated headers) are added ``PUBLIC``.
#]=======================================================================]

include_guard(GLOBAL)

include(ca_common)

function(ca_add_library name)
    cmake_parse_arguments(ARG "STATIC;SHARED;OBJECT" ""
        "SOURCES;HEADERS;UI;RESOURCES;DEPS;PRIVATE_DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_library "${name}")

    set(_type STATIC)
    if(ARG_SHARED)
        set(_type SHARED)
    elseif(ARG_OBJECT)
        set(_type OBJECT)
    endif()
    if(ARG_STATIC AND (ARG_SHARED OR ARG_OBJECT) OR (ARG_SHARED AND ARG_OBJECT))
        message(FATAL_ERROR "ca_add_library(${name}): choose one of STATIC, SHARED, OBJECT")
    endif()

    set(_files ${ARG_HEADERS} ${ARG_SOURCES} ${ARG_UI} ${ARG_RESOURCES})
    if(NOT _files)
        message(FATAL_ERROR
            "ca_add_library(${name}): no files, use ca_add_interface for header-only components")
    endif()

    add_library(${name} ${_type} ${_files})
    if(ARG_HEADERS)
        target_sources(${name} PUBLIC FILE_SET HEADERS
            BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
            FILES ${ARG_HEADERS})
    endif()
    if(ARG_INCLUDE_DIRS)
        target_include_directories(${name} PUBLIC ${ARG_INCLUDE_DIRS})
    endif()
    target_compile_features(${name} PUBLIC cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} PUBLIC ${ARG_DEPS})
    endif()
    if(ARG_PRIVATE_DEPS)
        target_link_libraries(${name} PRIVATE ${ARG_PRIVATE_DEPS})
    endif()
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    _ca_apply_qt_tools(${name})
    _ca_track_path(${name})
endfunction()
