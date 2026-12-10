cmake_minimum_required(VERSION 3.23)

foreach(_lib QtLib QtLibTest)
    get_target_property(_type ${_lib} TYPE)
    get_target_property(_sources ${_lib} INTERFACE_SOURCES)
    if(NOT _type STREQUAL "INTERFACE_LIBRARY")
        message(FATAL_ERROR "${_lib} must be an INTERFACE library, got: ${_type}")
    endif()
    if(_sources)
        message(FATAL_ERROR "${_lib} must not contain its own code, found: ${_sources}")
    endif()
endforeach()

get_target_property(_qtlib_libs QtLib INTERFACE_LINK_LIBRARIES)
foreach(_module Widgets Core)
    if(NOT "${_qtlib_libs}" MATCHES "Qt${QT_VERSION_MAJOR}::${_module}")
        message(FATAL_ERROR "QtLib does not link Qt${QT_VERSION_MAJOR}::${_module}")
    endif()
endforeach()

get_target_property(_qtlibtest_libs QtLibTest INTERFACE_LINK_LIBRARIES)
foreach(_dependency QtLib Qt${QT_VERSION_MAJOR}::Test)
    if(NOT "${_qtlibtest_libs}" MATCHES "${_dependency}")
        message(FATAL_ERROR "QtLibTest does not link ${_dependency}")
    endif()
endforeach()

ca_add_test(tst_qt_lib_test
    SOURCES
        tst_qt_lib_test.cpp
    DEFINITIONS
        EXPECTED_QT_MAJOR=${QT_VERSION_MAJOR}
)
