#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::QuickNativeStyle" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::QuickNativeStyle APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::QuickNativeStyle PROPERTIES
  IMPORTED_IMPLIB_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libQt6QuickNativeStyle.a"
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/bin/Qt6QuickNativeStyle.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::QuickNativeStyle )
list(APPEND _cmake_import_check_files_for_Qt6::QuickNativeStyle "${_IMPORT_PREFIX}/lib/libQt6QuickNativeStyle.a" "${_IMPORT_PREFIX}/bin/Qt6QuickNativeStyle.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
