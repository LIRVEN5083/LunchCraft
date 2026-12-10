#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::QuickShapesDesignHelpers" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::QuickShapesDesignHelpers APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::QuickShapesDesignHelpers PROPERTIES
  IMPORTED_IMPLIB_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libQt6QuickShapesDesignHelpers.a"
  IMPORTED_LINK_DEPENDENT_LIBRARIES_RELWITHDEBINFO "Qt6::Gui;Qt6::Quick;Qt6::QuickShapes"
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/bin/Qt6QuickShapesDesignHelpers.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::QuickShapesDesignHelpers )
list(APPEND _cmake_import_check_files_for_Qt6::QuickShapesDesignHelpers "${_IMPORT_PREFIX}/lib/libQt6QuickShapesDesignHelpers.a" "${_IMPORT_PREFIX}/bin/Qt6QuickShapesDesignHelpers.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
