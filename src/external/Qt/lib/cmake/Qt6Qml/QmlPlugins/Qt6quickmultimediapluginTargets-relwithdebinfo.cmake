#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::quickmultimediaplugin" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::quickmultimediaplugin APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::quickmultimediaplugin PROPERTIES
  IMPORTED_COMMON_LANGUAGE_RUNTIME_RELWITHDEBINFO ""
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/qml/QtMultimedia/quickmultimediaplugin.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::quickmultimediaplugin )
list(APPEND _cmake_import_check_files_for_Qt6::quickmultimediaplugin "${_IMPORT_PREFIX}/qml/QtMultimedia/quickmultimediaplugin.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
