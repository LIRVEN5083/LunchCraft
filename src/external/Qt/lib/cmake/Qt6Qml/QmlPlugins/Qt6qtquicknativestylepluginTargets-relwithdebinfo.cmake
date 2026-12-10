#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::qtquicknativestyleplugin" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::qtquicknativestyleplugin APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::qtquicknativestyleplugin PROPERTIES
  IMPORTED_COMMON_LANGUAGE_RUNTIME_RELWITHDEBINFO ""
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/qml/QtQuick/NativeStyle/qtquicknativestyleplugin.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::qtquicknativestyleplugin )
list(APPEND _cmake_import_check_files_for_Qt6::qtquicknativestyleplugin "${_IMPORT_PREFIX}/qml/QtQuick/NativeStyle/qtquicknativestyleplugin.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
