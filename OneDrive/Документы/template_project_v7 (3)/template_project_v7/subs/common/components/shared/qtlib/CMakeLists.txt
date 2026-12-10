cmake_minimum_required(VERSION 3.23)

ca_add_interface(QtLib
    DEPS
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Core
)

scan_current_dir()
