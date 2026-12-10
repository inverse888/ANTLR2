cmake_minimum_required(VERSION 3.23)

get_filename_component(_project_folder "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
string(MAKE_C_IDENTIFIER "${_project_folder}" _project_name)
project(${_project_name} VERSION 1.0.0 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")
include(project_settings)

add_subdirectory(subs)

include(project_finalize)
