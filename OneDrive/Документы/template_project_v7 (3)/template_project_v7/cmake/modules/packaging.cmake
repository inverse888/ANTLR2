#[=======================================================================[.rst:
packaging
---------

CPack packaging of the project in three parts:

* **applications** — the subproject executables (``sender``, ``receiver``…)
  with a menu entry on Linux (``.desktop``) and desktop/start-menu shortcuts
  in the Qt Installer Framework installer on Windows;
* **documentation** — the built Sphinx and Doxygen HTML (when
  ``BUILD_DOCS`` is ``ON``);
* **source** — the source code archive.

Generators: ``DEB`` + ``TGZ`` on Linux, ``IFW`` + ``ZIP`` on Windows,
``TGZ`` + ``ZIP`` for the source package.

Templates live in ``cpack``: ``DEB/application.desktop.in``,
``DEB/scripts/postinst`` / ``postrm`` and ``IFW/scripts/installscript.qs.in``.

.. cmake:command:: packaging_add_application

  ::

    packaging_add_application(TARGET <target> [DISPLAY_NAME <name>])

  Installs ``<target>`` into ``bin`` (component ``applications``) and
  registers its shortcut named ``<name>`` (the target name by default).
  On Windows runs ``windeployqt`` on the installed executable.

.. cmake:command:: packaging_add_documentation

  ::

    packaging_add_documentation()

  Installs the built documentation into ``share/doc/<project>``
  (component ``documentation``). Does nothing without the ``docs`` target.

.. cmake:command:: packaging_setup

  ::

    packaging_setup()

  Sets the ``CPACK_*`` variables, includes ``CPack`` and declares the
  components. Call it once at the end of the root ``CMakeLists.txt``.
  Then ``cmake --build <build> --target package`` builds the application
  and documentation packages and ``--target package_source`` the source one.
#]=======================================================================]

include_guard(GLOBAL)
include(GNUInstallDirs)

set(PACKAGING_TEMPLATES_DIR "${CMAKE_SOURCE_DIR}/cpack")

function(packaging_add_application)
    cmake_parse_arguments(ARG "" "TARGET;DISPLAY_NAME" "" ${ARGN})
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "packaging_add_application: TARGET is required")
    endif()
    if(NOT ARG_DISPLAY_NAME)
        set(ARG_DISPLAY_NAME "${ARG_TARGET}")
    endif()

    install(TARGETS ${ARG_TARGET}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        COMPONENT applications
    )

    if(WIN32)
        get_target_property(_qmake Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
        get_filename_component(_qt_bin "${_qmake}" DIRECTORY)
        find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin}")
        if(WINDEPLOYQT_EXECUTABLE)
            install(CODE "execute_process(COMMAND \"${WINDEPLOYQT_EXECUTABLE}\" --no-translations
                \"\${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_BINDIR}/${ARG_TARGET}.exe\")"
                COMPONENT applications)
        else()
            message(WARNING "windeployqt not found: Qt DLLs will not be packaged")
        endif()
    elseif(UNIX AND NOT APPLE)
        string(REGEX REPLACE "[\r\n]" " " DESKTOP_NAME "${ARG_DISPLAY_NAME}")
        string(REPLACE "\\" "\\\\" DESKTOP_NAME "${DESKTOP_NAME}")
        set(DESKTOP_EXEC "${ARG_TARGET}")
        configure_file("${PACKAGING_TEMPLATES_DIR}/DEB/application.desktop.in"
            "${CMAKE_CURRENT_BINARY_DIR}/${ARG_TARGET}.desktop" @ONLY)
        install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${ARG_TARGET}.desktop"
            DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
            COMPONENT applications
        )
    endif()

    set_property(GLOBAL APPEND PROPERTY PACKAGING_APPLICATIONS "${ARG_TARGET}")
    set_property(GLOBAL PROPERTY PACKAGING_DISPLAY_NAME_${ARG_TARGET} "${ARG_DISPLAY_NAME}")
endfunction()

function(packaging_add_documentation)
    if(NOT TARGET docs)
        return()
    endif()
    install(DIRECTORY "${CMAKE_BINARY_DIR}/docs/sphinx/"
        DESTINATION ${CMAKE_INSTALL_DOCDIR}
        COMPONENT documentation
        PATTERN ".doctrees" EXCLUDE
        PATTERN ".buildinfo" EXCLUDE
    )
    install(DIRECTORY "${CMAKE_BINARY_DIR}/docs/doxygen/html/"
        DESTINATION ${CMAKE_INSTALL_DOCDIR}/doxygen
        COMPONENT documentation
    )
    set_property(GLOBAL PROPERTY PACKAGING_HAS_DOCUMENTATION TRUE)
endfunction()

function(_packaging_write_ifw_script OUT_FILE)
    get_property(_apps GLOBAL PROPERTY PACKAGING_APPLICATIONS)
    set(_operations "")
    foreach(_app IN LISTS _apps)
        get_property(_name GLOBAL PROPERTY PACKAGING_DISPLAY_NAME_${_app})
        string(REGEX REPLACE "[<>:\"/\\|?*]" "_" _name "${_name}")
        string(REGEX REPLACE "[\r\n\t]" " " _name "${_name}")
        string(STRIP "${_name}" _name)
        string(REGEX REPLACE "[. ]+$" "" _name "${_name}")
        if(_name STREQUAL "")
            set(_name "${_app}")
        endif()
        foreach(_dir "@DesktopDir@" "@StartMenuDir@")
            string(APPEND _operations
                "        component.addOperation(\"CreateShortcut\", "
                "\"@TargetDir@/bin/${_app}.exe\", \"${_dir}/${_name}.lnk\", "
                "\"workingDirectory=@TargetDir@/bin\");\n")
        endforeach()
    endforeach()
    file(READ "${PACKAGING_TEMPLATES_DIR}/IFW/scripts/installscript.qs.in" _script)
    string(REPLACE "%IFW_SHORTCUTS%" "${_operations}" _script "${_script}")
    file(WRITE "${OUT_FILE}" "${_script}")
endfunction()

function(packaging_setup)
    set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
    set(CPACK_PACKAGE_VENDOR "RTU MIREA")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY
        "Qt Widgets application: person data (CRUD) in JSON, clean architecture")
    set(CPACK_PACKAGE_CONTACT "RTU MIREA <noreply@mirea.ru>")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
    set(CPACK_VERBATIM_VARIABLES ON)

    set(CPACK_COMPONENTS_ALL applications)
    get_property(_has_docs GLOBAL PROPERTY PACKAGING_HAS_DOCUMENTATION)
    if(_has_docs)
        list(APPEND CPACK_COMPONENTS_ALL documentation)
    endif()

    set(CPACK_SOURCE_GENERATOR "TGZ;ZIP")
    set(CPACK_SOURCE_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-source")
    set(CPACK_SOURCE_IGNORE_FILES
        "/build[^/]*/" "/\\.git/" "/\\.vscode/" "\\.user$" "/__pycache__/" "/CMakeLists\\.txt\\.user")

    if(WIN32)
        set(CPACK_GENERATOR "IFW;ZIP")
        set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
        set(CPACK_IFW_PACKAGE_NAME "${PROJECT_NAME}")
        set(CPACK_IFW_PACKAGE_TITLE "${PROJECT_NAME} ${PROJECT_VERSION}")
        set(CPACK_IFW_PACKAGE_PUBLISHER "RTU MIREA")
        set(CPACK_IFW_TARGET_DIRECTORY "@ApplicationsDir@/${PROJECT_NAME}")
        set(CPACK_IFW_PACKAGE_START_MENU_DIRECTORY "${PROJECT_NAME}")
    else()
        set(CPACK_GENERATOR "DEB;TGZ")
        set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
        set(CPACK_DEB_COMPONENT_INSTALL ON)
        set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
        set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
        set(CPACK_DEBIAN_APPLICATIONS_PACKAGE_SHLIBDEPS ON)
        set(CPACK_DEBIAN_DOCUMENTATION_PACKAGE_ARCHITECTURE "all")

        set(_scripts_dir "${CMAKE_BINARY_DIR}/cpack/DEB")
        file(COPY "${PACKAGING_TEMPLATES_DIR}/DEB/scripts/postinst"
                  "${PACKAGING_TEMPLATES_DIR}/DEB/scripts/postrm"
            DESTINATION "${_scripts_dir}"
            FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                             GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
        set(CPACK_DEBIAN_APPLICATIONS_PACKAGE_CONTROL_EXTRA
            "${_scripts_dir}/postinst;${_scripts_dir}/postrm")
    endif()

    include(CPack)

    cpack_add_component(applications
        DISPLAY_NAME "Приложения"
        DESCRIPTION "Подпроекты (sender, receiver и др.)"
        REQUIRED)
    if(_has_docs)
        cpack_add_component(documentation
            DISPLAY_NAME "Документация"
            DESCRIPTION "HTML-документация Sphinx и Doxygen")
    endif()

    if(WIN32)
        include(CPackIFW)
        set(_ifw_script "${CMAKE_BINARY_DIR}/cpack/IFW/installscript.qs")
        _packaging_write_ifw_script("${_ifw_script}")
        cpack_ifw_configure_component(applications SCRIPT "${_ifw_script}")
    endif()
endfunction()
