#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::TaskTree" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::TaskTree APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::TaskTree PROPERTIES
  IMPORTED_IMPLIB_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libQt6TaskTree.a"
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/bin/Qt6TaskTree.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::TaskTree )
list(APPEND _cmake_import_check_files_for_Qt6::TaskTree "${_IMPORT_PREFIX}/lib/libQt6TaskTree.a" "${_IMPORT_PREFIX}/bin/Qt6TaskTree.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
