set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

option(BUILD_TESTING "Build tests" ON)
option(BUILD_DOCS "Build documentation (Doxygen + Sphinx)" OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core Test)

if(BUILD_TESTING)
    include(CTest)
    enable_testing()
endif()

set(BOOTSTRAP_APP_MAIN
    "${CMAKE_SOURCE_DIR}/subs/common/components/infrastructure/bootstrap/basebootstrap/app/main.cpp")

include(cmake_extensions)
include(clean_architecture)
include(documentation)
include(packaging)
