#[=======================================================================[.rst:
documentation
-------------

Builds the project documentation: Doxygen for the C++ code and Sphinx for
the user and developer guides. Sphinx pulls the Doxygen XML in through
``breathe`` and documents the CMake modules through
``sphinxcontrib-moderncmakedomain``.

The documentation is built in two scopes:

* **the whole project** — every folder of ``subs``, target ``docs``;
* **one subproject** (``sender``, ``receiver``…) — its own folder plus the
  shared ``subs/common``, target ``docs_<subproject>``.

Input files live in ``docs/input``:

* ``doxygen/Doxyfile.in``, ``doxygen/doxs`` (pages), ``doxygen/style`` (CSS);
* ``sphinx/conf.py.in``, ``sphinx/rsts/public`` (for users),
  ``sphinx/rsts/private`` (for developers), ``sphinx/style`` (CSS);
* ``sphinx/subproject_index.rst.in`` — the main page of a subproject.

Output of the whole project goes to ``<build>/docs/doxygen`` and
``<build>/docs/sphinx``; output of a subproject to
``<build>/docs/subs/<subproject>/doxygen`` and ``.../sphinx``.

Targets of one scope: ``<prefix>_doxygen`` (HTML + XML), ``<prefix>_sphinx``
(depends on the Doxygen one) and ``<prefix>`` (both), where ``<prefix>`` is
``docs`` or ``docs_<subproject>``.

.. cmake:command:: docs_add_target

  ::

    docs_add_target()

  Adds ``docs_doxygen``, ``docs_sphinx`` and ``docs`` for the whole project.
  ``docs`` is part of the normal build. Enabled from the root
  ``CMakeLists.txt`` by ``-DBUILD_DOCS=ON``.

.. cmake:command:: docs_add_subproject

  ::

    docs_add_subproject(TARGET <target> [DISPLAY_NAME <n>])

  Call it from the ``CMakeLists.txt`` of a subproject. Adds
  ``docs_<target>_doxygen``, ``docs_<target>_sphinx`` and ``docs_<target>``
  for the folder of the calling ``CMakeLists.txt`` and ``subs/common``.
  These targets are not part of the normal build: run
  ``cmake --build <build> --target docs_<target>``. Does nothing when
  ``BUILD_DOCS`` is ``OFF``.
#]=======================================================================]

include_guard(GLOBAL)

set(DOCS_INPUT_DIR "${CMAKE_SOURCE_DIR}/docs/input")
set(DOCS_OUTPUT_DIR "${CMAKE_BINARY_DIR}/docs")

function(_docs_add_scope)
    cmake_parse_arguments(ARG "" "PREFIX;OUT;TITLE;INDEX" "INPUT;EXCLUDE" ${ARGN})

    find_package(Doxygen REQUIRED OPTIONAL_COMPONENTS dot)
    if(DOXYGEN_DOT_FOUND)
        set(DOXYGEN_HAVE_DOT YES)
    else()
        set(DOXYGEN_HAVE_DOT NO)
    endif()
    find_program(SPHINX_BUILD_EXECUTABLE
        NAMES sphinx-build
        HINTS "$ENV{HOME}/.local/bin"
        REQUIRED
    )

    set(DOCS_TITLE "${ARG_TITLE}")

    set(DOXYGEN_OUTPUT_DIR "${ARG_OUT}/doxygen")
    set(DOXYGEN_INPUT "")
    foreach(_dir IN LISTS ARG_INPUT)
        string(APPEND DOXYGEN_INPUT "\"${_dir}\" ")
    endforeach()
    configure_file("${DOCS_INPUT_DIR}/doxygen/Doxyfile.in"
        "${ARG_OUT}/Doxyfile" @ONLY)

    add_custom_target(${ARG_PREFIX}_doxygen
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DOXYGEN_OUTPUT_DIR}"
        COMMAND Doxygen::doxygen "${ARG_OUT}/Doxyfile"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Doxygen (${ARG_TITLE}): ${DOXYGEN_OUTPUT_DIR}/html/index.html"
        VERBATIM
    )

    set(SPHINX_OUTPUT_DIR "${ARG_OUT}/sphinx")
    set(DOXYGEN_XML_DIR "${DOXYGEN_OUTPUT_DIR}/xml")
    set(SPHINX_STYLE_DIR "${DOCS_INPUT_DIR}/sphinx/style")
    set(SPHINX_EXCLUDE_PATTERNS "")
    foreach(_rst IN LISTS ARG_EXCLUDE)
        string(APPEND SPHINX_EXCLUDE_PATTERNS "\"${_rst}\", ")
    endforeach()
    configure_file("${DOCS_INPUT_DIR}/sphinx/conf.py.in"
        "${ARG_OUT}/sphinx_conf/conf.py" @ONLY)

    set(_prepare_sources "")
    set(_sphinx_source "${DOCS_INPUT_DIR}/sphinx/rsts")
    if(ARG_INDEX)
        set(_sphinx_source "${ARG_OUT}/sphinx_src")
        set(_prepare_sources
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${_sphinx_source}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${DOCS_INPUT_DIR}/sphinx/rsts" "${_sphinx_source}"
            COMMAND ${CMAKE_COMMAND} -E copy
                "${ARG_INDEX}" "${_sphinx_source}/index.rst"
        )
    endif()

    add_custom_target(${ARG_PREFIX}_sphinx
        COMMAND ${CMAKE_COMMAND} -E make_directory "${SPHINX_OUTPUT_DIR}"
        ${_prepare_sources}
        COMMAND ${CMAKE_COMMAND} -E env
            LC_ALL=C.UTF-8
            LANG=C.UTF-8
            PYTHONWARNINGS=ignore
            "${SPHINX_BUILD_EXECUTABLE}" -q -b html
            -c "${ARG_OUT}/sphinx_conf"
            "${_sphinx_source}"
            "${SPHINX_OUTPUT_DIR}"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Sphinx (${ARG_TITLE}): ${SPHINX_OUTPUT_DIR}/index.html"
        VERBATIM
    )
    add_dependencies(${ARG_PREFIX}_sphinx ${ARG_PREFIX}_doxygen)
endfunction()

function(docs_add_target)
    _docs_add_scope(
        PREFIX docs
        OUT "${DOCS_OUTPUT_DIR}"
        TITLE "${PROJECT_NAME}"
        INPUT
            "${CMAKE_SOURCE_DIR}/subs"
            "${DOCS_INPUT_DIR}/doxygen/doxs"
    )
    add_custom_target(docs ALL DEPENDS docs_sphinx)
endfunction()

function(docs_add_subproject)
    cmake_parse_arguments(ARG "" "TARGET;DISPLAY_NAME" "" ${ARGN})
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "docs_add_subproject: TARGET is required")
    endif()
    if(NOT BUILD_DOCS)
        return()
    endif()
    if(NOT ARG_DISPLAY_NAME)
        set(ARG_DISPLAY_NAME "${ARG_TARGET}")
    endif()

    set(_out "${DOCS_OUTPUT_DIR}/subs/${ARG_TARGET}")
    set(_title "${PROJECT_NAME}: ${ARG_DISPLAY_NAME}")

    set(DOCS_SUBPROJECT_NAME "${ARG_DISPLAY_NAME}")
    set(DOCS_HEADING "Документация: ${ARG_DISPLAY_NAME}")
    string(LENGTH "${DOCS_HEADING}" _heading_length)
    string(REPEAT "=" ${_heading_length} DOCS_HEADING_LINE)
    configure_file("${DOCS_INPUT_DIR}/sphinx/subproject_index.rst.in"
        "${_out}/index.rst" @ONLY)

    _docs_add_scope(
        PREFIX docs_${ARG_TARGET}
        OUT "${_out}"
        TITLE "${_title}"
        INPUT
            "${CMAKE_SOURCE_DIR}/subs/common"
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "${DOCS_INPUT_DIR}/doxygen/doxs"
        INDEX "${_out}/index.rst"
        EXCLUDE "public/cmake.rst"
    )
    add_custom_target(docs_${ARG_TARGET} DEPENDS docs_${ARG_TARGET}_sphinx)
endfunction()
