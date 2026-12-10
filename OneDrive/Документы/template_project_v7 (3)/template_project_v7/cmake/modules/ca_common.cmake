#[=======================================================================[.rst:
ca_common
---------

Internal helpers of the ``ca_add_*`` functions: argument checks, Qt automatic
tools and the estimate of the longest build path.

.. cmake:command:: ca_check_path_length

  ::

    ca_check_path_length()

  On a Windows host, estimates the longest path in the build tree (object
  and ``moc`` files of the targets created with ``ca_add_*``) and prints a
  warning when the build directory plus that path comes close to the limit
  of 260 characters (``MAX_PATH``). The warning names the target, the lengths
  and the remedy: a shorter build directory or enabled long paths.
#]=======================================================================]

include_guard(GLOBAL)

function(_ca_check caller name)
    if(NOT name)
        message(FATAL_ERROR "${caller}: the target name is missing")
    endif()
    if(TARGET "${name}")
        message(FATAL_ERROR "${caller}: target '${name}' already exists")
    endif()
    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR
            "${caller}(${name}): unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
    endif()
endfunction()

function(_ca_track_path name)
    file(RELATIVE_PATH _dir "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
    string(LENGTH "${_dir}" _dir_length)
    string(LENGTH "${name}" _name_length)
    set(_stem_length 0)
    foreach(_file IN LISTS ARG_SOURCES ARG_UI ARG_HEADERS)
        get_filename_component(_stem "${_file}" NAME_WE)
        string(LENGTH "${_stem}" _length)
        if(_length GREATER _stem_length)
            set(_stem_length ${_length})
        endif()
    endforeach()
    get_target_property(_moc ${name} AUTOMOC)
    if(_moc)
        math(EXPR _path "${_dir_length} + 49 + 2 * ${_name_length} + ${_stem_length}")
    else()
        math(EXPR _path "${_dir_length} + 25 + ${_name_length} + ${_stem_length}")
    endif()
    get_property(_longest GLOBAL PROPERTY CA_LONGEST_BUILD_PATH)
    if(NOT _longest OR _path GREATER _longest)
        set_property(GLOBAL PROPERTY CA_LONGEST_BUILD_PATH ${_path})
        set_property(GLOBAL PROPERTY CA_LONGEST_BUILD_PATH_TARGET ${name})
    endif()
endfunction()

function(ca_check_path_length)
    if(NOT CMAKE_HOST_WIN32)
        return()
    endif()
    get_property(_longest GLOBAL PROPERTY CA_LONGEST_BUILD_PATH)
    if(NOT _longest)
        return()
    endif()
    get_property(_target GLOBAL PROPERTY CA_LONGEST_BUILD_PATH_TARGET)
    string(LENGTH "${CMAKE_BINARY_DIR}" _binary_length)
    math(EXPR _total "${_binary_length} + 1 + ${_longest}")
    if(_total GREATER 250)
        message(WARNING
            "Windows limits a path to 260 characters. The longest path in the build tree "
            "(target ${_target}) is about ${_longest} characters, the build directory "
            "${CMAKE_BINARY_DIR} adds ${_binary_length}: ${_total} in total. "
            "Use a shorter build directory or enable long paths in Windows.")
    endif()
endfunction()

function(_ca_apply_qt_tools name)
    set(_qt OFF)
    foreach(_dep IN LISTS ARG_DEPS ARG_PRIVATE_DEPS)
        if(_dep MATCHES "^Qt")
            set(_qt ON)
        endif()
    endforeach()
    set(_ui OFF)
    set(_qrc OFF)
    foreach(_file IN LISTS ARG_SOURCES ARG_UI ARG_RESOURCES)
        if(_file MATCHES "\\.ui$")
            set(_ui ON)
        elseif(_file MATCHES "\\.qrc$")
            set(_qrc ON)
        endif()
    endforeach()
    if(_qt OR _ui)
        set_property(TARGET ${name} PROPERTY AUTOMOC ON)
    endif()
    if(_ui)
        set_property(TARGET ${name} PROPERTY AUTOUIC ON)
    endif()
    if(_qrc)
        set_property(TARGET ${name} PROPERTY AUTORCC ON)
    endif()
endfunction()
