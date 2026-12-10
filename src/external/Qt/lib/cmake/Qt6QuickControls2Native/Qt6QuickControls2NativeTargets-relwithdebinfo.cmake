#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::QuickControls2Native" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::QuickControls2Native APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::QuickControls2Native PROPERTIES
  IMPORTED_IMPLIB_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libQt6QuickControls2Native.a"
  IMPORTED_LINK_DEPENDENT_LIBRARIES_RELWITHDEBINFO "Qt6::QuickControls2Windows;Qt6::Qml"
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/bin/Qt6QuickControls2Native.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::QuickControls2Native )
list(APPEND _cmake_import_check_files_for_Qt6::QuickControls2Native "${_IMPORT_PREFIX}/lib/libQt6QuickControls2Native.a" "${_IMPORT_PREFIX}/bin/Qt6QuickControls2Native.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
