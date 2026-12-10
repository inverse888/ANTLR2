cmake_minimum_required(VERSION 3.23)

ca_add_interface(QtLibTest
    DEPS
        QtLib
        Qt${QT_VERSION_MAJOR}::Test
)

scan_current_dir()
