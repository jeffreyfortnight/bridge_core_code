/*++
    Copyright (c) Microsoft Corporation.  All rights reserved.
--*/
#pragma once

extern "C"
{

#define FACILITY_PACKAGING 0x0084 // 0x8084XXXX

#define MAKE_PACKAGING_ERROR(x) MAKE_HRESULT(SEVERITY_ERROR, FACILITY_PACKAGING, (x))

#define PACKAGING_E_VALIDATION_FAILED      MAKE_PACKAGING_ERROR(0x0001) // 0x80840001

//
// Returns the package full name for the specified application manifest.
// The returned string must be freed by the caller using CoTaskMemFree.
//
HRESULT
WINAPI
GetPackageFullNameFromManifest(
    _In_ PCWSTR manifestPath,
    _Out_ WCHAR** packageFullName
    );

//
// Returns the package family name for the specified application manifest.
// The returned string must be freed by the caller using CoTaskMemFree.
//
HRESULT
WINAPI
GetPackageFamilyNameFromManifest(
    _In_ PCWSTR manifestPath,
    _Out_ WCHAR** packageFamilyName
);

//
// Returns the package full name for the specified parameters.
// The returned string must be freed by the caller using CoTaskMemFree.
//
HRESULT
WINAPI
GetPackageFullNameFromInfo(
    _In_ PCWSTR packageName,
    _In_ PCWSTR packageVersion,
    _In_ PCWSTR packageArchitecture,
    _In_ PCWSTR packageResourceId,
    _In_ PCWSTR packagePublisher,
    _Out_ WCHAR** packageFullName
    );

//
// Returns the package version for the specified application manifest.
//
HRESULT
WINAPI
GetPackageVersionFromManifest(
    _In_ PCWSTR manifestPath,
    _Out_ UINT64* packageVersion
    );

//
// Parses the manifest and validates the schema
//
HRESULT
WINAPI
ValidateSchemaForManifest(
    _In_ PCWSTR manifestPath,
    _Out_ WCHAR** pParsingError
    );

//
// Returns if the provided manifest is an ERA 
//
HRESULT
WINAPI
GetIsTitlePartition(
    _In_ PCWSTR manifestPath,
    _Out_ BOOL* pIsTitlePartition
    );

//
// Returns if the provided manifest is GameCore
//
HRESULT
WINAPI
GetIsGameCorePartition(
    _In_ PCWSTR manifestPath,
    _Out_ BOOL* pIsGameCorePartition
    );

//
// Returns the package full and family names for the specified game config.
// The returned strings must be freed by the caller using CoTaskMemFree. Also
// returns a detailed failure string in failure cases to give more information
// about why the parsing failed.
//
HRESULT
WINAPI
GetPackageInfoFromGameConfig(
    _In_ PCWSTR gameConfigPath,
    _Out_ WCHAR** packageFullName,
    _Out_ WCHAR** packageFamilyName,
    _Out_ WCHAR** pParsingError
);

//
// Validates the schema for a MicrosoftGame.config and returns warnings for
// parts of the config that we are able to validate in addition to the schema.
//
HRESULT
WINAPI
PackagingValidateGameConfig(
    _In_ PCWSTR gameConfigPath,
    _Out_ WCHAR** pValidationWarnings
);

HRESULT
WINAPI
VerifyTargetDeviceFromGameConfig(
    _In_ PCWSTR gameConfigPath,
    _In_ PCWSTR deviceType,
    _Out_ bool *pDeviceMatchesConfig
);

}