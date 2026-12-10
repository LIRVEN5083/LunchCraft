#----------------------------------------------------------------
# Generated CMake target import file for configuration "RelWithDebInfo".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "Qt6::QuickControls2Windows" for configuration "RelWithDebInfo"
set_property(TARGET Qt6::QuickControls2Windows APPEND PROPERTY IMPORTED_CONFIGURATIONS RELWITHDEBINFO)
set_target_properties(Qt6::QuickControls2Windows PROPERTIES
  IMPORTED_IMPLIB_RELWITHDEBINFO "${_IMPORT_PREFIX}/lib/libQt6QuickControls2Windows.a"
  IMPORTED_LINK_DEPENDENT_LIBRARIES_RELWITHDEBINFO "Qt6::Core;Qt6::Gui;Qt6::Qml;Qt6::QuickControls2WindowsStyleImpl;Qt6::Quick;Qt6::QuickTemplates2;Qt6::QuickControls2Fusion;Qt6::QuickNativeStyle"
  IMPORTED_LOCATION_RELWITHDEBINFO "${_IMPORT_PREFIX}/bin/Qt6QuickControls2Windows.dll"
  )

list(APPEND _cmake_import_check_targets Qt6::QuickControls2Windows )
list(APPEND _cmake_import_check_files_for_Qt6::QuickControls2Windows "${_IMPORT_PREFIX}/lib/libQt6QuickControls2Windows.a" "${_IMPORT_PREFIX}/bin/Qt6QuickControls2Windows.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
