# Copyright (C) 2026 The Qt Company Ltd.
# SPDX-License-Identifier: BSD-3-Clause

# Includes Qt's public CMake helper files. Packages that are usable without the
# Qt6 package, like the Tools packages, include this file directly.

# Provides the include guard macro that the helper files use.
include("${CMAKE_CURRENT_LIST_DIR}/QtPublicCMakeIncludeGuardHelpers.cmake")

set(__qt_public_files_to_include
    QtFeature
    QtFeatureCommon
    QtPublicAndroidHelpers
    QtPublicAppleHelpers
    QtPublicCMakeHelpers
    QtPublicCMakeVersionHelpers
    QtPublicDependencyHelpers
    QtPublicExternalProjectHelpers
    QtPublicFinalizerHelpers
    QtPublicFindPackageHelpers
    QtPublicGitHelpers
    QtPublicJsonHelpers
    QtPublicPluginHelpers
    QtPublicPluginHelpers_v2
    QtPublicSbomAttributionHelpers
    QtPublicSbomBuildToolHelpers
    QtPublicSbomCommonGenerationHelpers
    QtPublicSbomCpeHelpers
    QtPublicSbomCycloneDXHelpers
    QtPublicSbomDocumentNamespaceHelpers
    QtPublicSbomDepHelpers
    QtPublicSbomExternalReferenceHelpers
    QtPublicSbomFileHelpers
    QtPublicSbomGenerationHelpers
    QtPublicSbomGenerationCycloneDXHelpers
    QtPublicSbomHelpers
    QtPublicSbomLicenseHelpers
    QtPublicSbomOpsHelpers
    QtPublicSbomPurlHelpers
    QtPublicSbomPythonHelpers
    QtPublicSbomQtEntityHelpers
    QtPublicSbomRelationshipHelpers
    QtPublicSbomSystemDepHelpers
    QtPublicTargetHelpers
    QtPublicTestHelpers
    QtPublicToolHelpers
    QtPublicWalkLibsHelpers
    QtPublicWindowsHelpers
)
foreach(__qt_public_file_to_include IN LISTS __qt_public_files_to_include)
    include("${CMAKE_CURRENT_LIST_DIR}/${__qt_public_file_to_include}.cmake")
endforeach()

unset(__qt_public_files_to_include)
