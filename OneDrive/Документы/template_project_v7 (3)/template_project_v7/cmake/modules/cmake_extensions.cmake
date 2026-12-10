#[=======================================================================[.rst:
cmake_extensions
----------------

Helper functions of the project: automatic connection of subdirectories
and the ``help_project`` target.

.. cmake:command:: scan_current_dir

  ::

    scan_current_dir()

  Adds every subfolder of the current source directory that has its own
  ``CMakeLists.txt`` with ``add_subdirectory()``. ``tests`` folders are
  added only when ``BUILD_TESTING`` is ``ON``. New folders are picked up on
  the next CMake configure.

.. cmake:command:: help_add_target

  ::

    help_add_target()

  Adds the ``help_project`` target that prints the project name and version,
  the Qt version, the options, every target with its type and the main
  build commands. Call it after all subdirectories are added.

.. cmake:command:: help_print

  ::

    help_print()

  Prints the same help text during configuration.

.. cmake:command:: help_collect_targets

  ::

    help_collect_targets(<out-var> <dir>)

  Recursively collects the names of all targets defined in ``<dir>`` and below.
#]=======================================================================]

include_guard(GLOBAL)

function(scan_current_dir)
    file(GLOB _children "${CMAKE_CURRENT_SOURCE_DIR}/*")
    foreach(_child IN LISTS _children)
        if(IS_DIRECTORY "${_child}" AND EXISTS "${_child}/CMakeLists.txt")
            get_filename_component(_name "${_child}" NAME)
            if(_name STREQUAL "tests" AND NOT BUILD_TESTING)
                continue()
            endif()
            add_subdirectory("${_child}")
        endif()
    endforeach()
endfunction()

function(help_collect_targets OUT_VAR DIR)
    get_property(_targets DIRECTORY "${DIR}" PROPERTY BUILDSYSTEM_TARGETS)
    get_property(_subdirs DIRECTORY "${DIR}" PROPERTY SUBDIRECTORIES)
    foreach(_subdir IN LISTS _subdirs)
        help_collect_targets(_sub_targets "${_subdir}")
        list(APPEND _targets ${_sub_targets})
    endforeach()
    set(${OUT_VAR} "${_targets}" PARENT_SCOPE)
endfunction()

function(help_describe_targets OUT_VAR)
    help_collect_targets(_targets "${CMAKE_SOURCE_DIR}")
    list(SORT _targets)
    set(_lines "")
    foreach(_target IN LISTS _targets)
        if(_target MATCHES "^(Experimental|Nightly|Continuous)")
            continue()
        endif()
        get_target_property(_type ${_target} TYPE)
        string(APPEND _lines "  ${_target} (${_type})\n")
    endforeach()
    set(${OUT_VAR} "${_lines}" PARENT_SCOPE)
endfunction()

function(help_build_text OUT_VAR)
    help_describe_targets(_targets)
    set(_text "")
    string(APPEND _text "${PROJECT_NAME} ${PROJECT_VERSION}\n")
    string(APPEND _text "Qt major version: ${QT_VERSION_MAJOR}\n")
    string(APPEND _text "\nOptions:\n")
    string(APPEND _text "  BUILD_TESTING = ${BUILD_TESTING}   (-DBUILD_TESTING=ON|OFF)\n")
    string(APPEND _text "  BUILD_DOCS    = ${BUILD_DOCS}   (-DBUILD_DOCS=ON|OFF)\n")
    string(APPEND _text "\nTargets:\n${_targets}")
    string(APPEND _text "\nCommands:\n")
    string(APPEND _text "  cmake -S . -B build\n")
    string(APPEND _text "  cmake --build build\n")
    string(APPEND _text "  ctest --test-dir build --output-on-failure\n")
    string(APPEND _text "  cmake --build build --target help_project\n")
    string(APPEND _text "  cmake --build build --target docs            (BUILD_DOCS=ON)\n")
    string(APPEND _text "  cmake --build build --target docs_<subproject>  (BUILD_DOCS=ON)\n")
    string(APPEND _text "  cmake --build build --target package\n")
    string(APPEND _text "  cmake --build build --target package_source\n")
    set(${OUT_VAR} "${_text}" PARENT_SCOPE)
endfunction()

function(help_print)
    help_build_text(_text)
    message(STATUS "\n${_text}")
endfunction()

function(help_add_target)
    help_build_text(_text)
    set(_file "${CMAKE_BINARY_DIR}/help_project.txt")
    file(WRITE "${_file}" "${_text}")
    add_custom_target(help_project
        COMMAND ${CMAKE_COMMAND} -E cat "${_file}"
        COMMENT "Project help"
        VERBATIM
    )
endfunction()
