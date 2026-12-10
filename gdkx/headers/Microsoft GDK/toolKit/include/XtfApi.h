// Copyright (c) Microsoft Corporation. All rights reserved.


#ifndef _XTFAPI_H_
#define _XTFAPI_H_

STDAPI XtfGetErrorText
(
    // Input: The XTF HRESULT to lookup
    _In_ HRESULT xtfHResult,

    // Output: Error Message
    _Out_writes_z_(*errorMessageBufferLength) PWSTR errorMessageBuffer,  

    // Output: Length of errorMessageBuffer buffer in WCHAR
    _Inout_ UINT32 *errorMessageBufferLength,

    // Output: Guidance to the user on how to address the error
    _Out_writes_z_(*userActionTextBufferLength) PWSTR userActionTextBuffer,

    // Output: Length of userActionTextBuffer buffer in WCHAR
    _Inout_ UINT32 *userActionTextBufferLength
);

STDAPI XtfGetErrorTextA
(
    // Input: The XTF HRESULT to lookup
    _In_ HRESULT xtfHResult,

    // Output: Error Message
    _Out_writes_z_(*errorMessageBufferLength) PSTR errorMessageBuffer,  

    // Output: Length of errorMessageBuffer buffer in CHAR
    _Inout_ UINT32 *errorMessageBufferLength,

    // Output: Guidance to the user on how to address the error
    _Out_writes_z_(*userActionTextBufferLength) PSTR userActionTextBuffer,

    // Output: Length of userActionTextBuffer buffer in CHAR
    _Inout_ UINT32 *userActionTextBufferLength
);

STDAPI XtfGetAvailableSpaceForAppInstallation
(
    // Input: Address of the console
    __in PCWSTR address,

    // Input: Name of storage device to check available space for
    // "Internal" and nullptr specify the internal hard drive 
    __in_opt PCWSTR storageName,

    // The amount of space available for application installation in bytes
    __out UINT64 *bytes
);

STDAPI XtfCaptureRecordedGameClip 
( 
    // Input: Address of the console
    _In_ PCWSTR address,

    // Input: The full file name including path of the file that the video clip will be written to
    _In_ PCWSTR fullFileName,         

    // Input: The number of seconds of video to return from the "current time" backwards. 
    // Min is 6 seconds. Max is 300 seconds.
    _In_ UINT32 numSeconds            
);

typedef PVOID XtfConsoleInfo;

enum XtfConsoleFieldId
{
    ToolsIPAddress = 0,
    ConsoleIPAddress = 1,
    AccessKey = 2,
    ConsoleId = 3,
    CertType = 4,
    HostName = 5,
    DeviceId = 6,
    DeviceType = 7,
    DeviceTypeVal = 8,
    SystemMajorVersion = 9,
    SystemMinorVersion = 10,
    SystemBuildVersion = 11,
    SystemRevisionVersion = 12,
    MaximumConsoleFieldId,
};

//XtfConsoleCertType moved to lib\common

enum XtfConsoleFieldType
{
    FieldTypeUINT32 = 1,
    FieldTypePWCHAR = 2,
};

STDAPI XtfGetConsoleInfoList
(
    __in PCWSTR address,
    __out XtfConsoleInfo* hConsoleInfo
);

STDAPI XtfGetConsoleFieldValue
(
    __in XtfConsoleInfo hConsoleInfo,
    __in XtfConsoleFieldId field,
    __out XtfConsoleFieldType* fieldType,
    __out_bcount_part(*cbBuffer, *cbBuffer) BYTE* buffer,
    __inout UINT32* cbBuffer
);

STDAPI_(VOID) XtfCloseConsoleInfoList
(
    __in XtfConsoleInfo hConsoleInfo
);

typedef PVOID XtfPackageInfo;

// Register a Package deployed to the title scratch drive. 
STDAPI XtfRegisterPackage
(
    // Input: Address of the console
    __in  PCWSTR address,
    // Input: The path to the package to register 
    __in  PCWSTR titleScratchRelativePath,
    // Output: Information about the package that was registered. Use XtfClosePackageInfo to free packageInfo.
    __out XtfPackageInfo* packageInfo
);


// Register a Package from a network share
STDAPI XtfRegisterNetworkSharePackage
(
    // Input: Address of the console
    __in  LPCWSTR address,
    // Input: The path to the package to register 
    __in  LPCWSTR sharePath,
    // Input: The username to authenticate against the path with
    __in  LPCWSTR userName,
    // Input: The password to authenticate against the path with
    __in  LPCWSTR password,
    // Output: Information about the package that was registered. Use XtfClosePackageInfo to free packageInfo.
    __out XtfPackageInfo* packageInfo                                     
);

// Register all packages on a drive
STDAPI XtfRegisterAllPackagesOnDrive
(
    // Input: Address of the console
    __in  LPCWSTR address,
    // Input: The drive to register packages on
    __in  DWORD drive,
    // Output: Information about the packages that were registered.
    __out LPBSTR pbstrPackageList
);

// Register package on drive
STDAPI XtfRegisterPackageOnDrive
(
    // Input: Address of the console
    __in  LPCWSTR address,
    // Input: The package full name of the package to register
    __in  PCWSTR packageFullName,
    // Input: The drive to register the package on
    __in  DWORD drive,
    // Output: Information about the package that was registered. Use XtfClosePackageInfo to free packageInfo.
    __out XtfPackageInfo* packageInfo
);


// Get the PackageFullName from an XtfPackageInfo
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if packageFullName is not large enough. The required buffer length is returned in packageFullNameBufferLength.
STDAPI XtfGetPackageFullName
(
    // Input: Information object for the package 
    __in XtfPackageInfo packageInfo,
    // Output: Package full name
    __out_ecount_opt(*packageFullNameBufferLength) PWSTR packageFullName,
    // Input/Output: Length of packageFullName buffer in WCHAR
    __inout UINT32 *packageFullNameBufferLength
);

// Get the count of AUMIDs from an XtfPackageInfo 
STDAPI XtfGetCountofAppUserModelIds
(
    // Input: Information object for the package 
    __in XtfPackageInfo packageInfo,
    // Output: Number of AUMIDs in the info
    __out UINT32 *countOfAUMIDs                                        
);

// Get the AUMIDs at a index from an XtfPackageInfo
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if aumid is not large enough. The required buffer length is returned in aumidBufferLength.
STDAPI XtfGetAumid
(
    // Input: Information object for the package 
    __in XtfPackageInfo packageInfo,
    // Input: Index of AMUID in the package
    __in UINT32 aumidIndex,
    // Output: AUMID at the given index for the package
    __out_ecount_opt(*aumidBufferLength) PWSTR aumid,
    // Input/Output: Length of aumid buffer in WCHAR
    __inout UINT32 *aumidBufferLength
);

// Free the packageInfo once you have finished with it
STDAPI_(VOID) XtfClosePackageInfo
(
    // Input: Information object for the package 
    __in XtfPackageInfo packageInfo
);

// UnRegister a Package deployed to title scratch. 
STDAPI XtfUnregisterPackage
(
    // Input: Address of the console
    __in  PCWSTR address,
    // Input: Package full name to unregister
    __in  PCWSTR packageFullName
);

// Returns the amount of time in milliseconds that the OS has been running for. For the System OS, this is the time 
// since the console was booted. For the Exclusive Resource OS, this is the time since the game was launched.
STDAPI XtfGetSystemUpTime
(
    // Input: Address of the console
    __in PCWSTR address,

    // The amount of time the System OS has been running for in milliseconds. If the value is not required, pass in nullptr.
    __out_opt UINT64* systemUpTimeSystem,

    // The amount of time the Exclusive Resource OS has been running for in milliseconds. If the value is not required, pass in nullptr.
    __out_opt UINT64* systemUpTimeTitle
);

// Spins and blocks until either the console is ready or a timeout occurs
// Returns S_OK - success, 
//         ERROR_TIMEOUT - timeout
//         E_INVALIDARG - address invalid
STDAPI
XtfWaitForConsoleOSReady(

    // Input: Address of the console
    __in PCWSTR address,

    // Input: Timeout in milliseconds before we fail and return ERROR_TIMEOUT
    __in const UINT32 timeoutMS
);

// Overlay Folder management Xtf APIs for use with PC side utilities.

// Configure an overlay folder for a specific PFN on a console
STDAPI XtfSetOverlayFolder
(
    // Input: Address of the console
    _In_z_ PCWSTR address,
    // Input: Target package full name
    _In_z_ PCWSTR packageFullName,
    // Input: Path to desired overlay folder
    _In_z_ PCWSTR overlayFolderPath
);

// Clears all overlay folder settings for a console
STDAPI XtfClearAllOverlayFolders
(
    // Input: Address of the console
    _In_z_ PCWSTR address
);

// Get the overlay folder for a specific PFN on a console.
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if overlayFolderPath is not
// large enough. The required buffer length is returned in
// overlayFolderPathLength.
STDAPI XtfGetOverlayFolder
(
    // Input: Address of the console
    _In_z_ PCWSTR address,
    // Input: Target package full name
    _In_z_ PCWSTR packageFullName,
    // Output: Path to the overlay folder for the specified PFN
    _Out_writes_opt_z_(*overlayFolderPathLength) PWSTR overlayFolderPath,
    // Input/Output: Length of the overlay folder path in WCHAR
    _Inout_ UINT32* overlayFolderPathLength
);

// Credential management Xtf APIs for use with PC side utilities.
typedef PVOID XtfNetworkCredentials;

// Add a credential set to a console
STDAPI XtfAddCredential
(
    // Input: Address of the console
    _In_z_ LPCWSTR address,
    // Input: Target server / share name
    _In_z_ LPCWSTR serverName,
    // Input: User name to use: domain\user format
    _In_z_ LPCWSTR userName,
    // Input: Password for the user name
    _In_z_ LPCWSTR password
);

// Remove a credential set from a console
STDAPI XtfRemoveCredential
(
    // Input: Address of the console
    _In_z_ LPCWSTR address,
    // Input: Target server / share name to remove
    _In_z_ LPCWSTR serverName
);

// Get the list of credentials on a console.
STDAPI XtfGetCredentialInfoList
(
    // Input: Address of the console
    _In_z_ LPCWSTR address,
    // Output: Information about all credentials on the console
    _Out_ XtfNetworkCredentials* credentialInfo
);

// Free credential info data
STDAPI_(VOID) XtfCloseCredentialInfoList
(
    // Input: Information about all credentials on a console
    _In_ XtfNetworkCredentials credentialInfo
);

// Get the count of credentials in the info
STDAPI XtfGetCredentialInfoCount
(
    // Input: Information about all credentials on a console
    _In_ XtfNetworkCredentials credentialInfo,
    // Output: Number of credentials in the info
    _Out_ UINT32* count
);

// Get the target name at the index from the credential info
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if serverName is not large
// enough. The required buffer length is returned in serverNameLength.
STDAPI XtfGetCredentialServerName
(
    // Input: Information about all credentials on a console
    _In_  XtfNetworkCredentials credentialInfo,
    // Input: Index of credential in the info to retrieve
    _In_ UINT32 credentialIndex,
    // Output: Target server / share name for the index
    _Out_writes_z_(*serverNameLength) PWSTR serverName,
    // Input/Output: Length of the server name buffer in WCHAR
    _Inout_ UINT32* serverNameLength
);

// Get the user name at the index from the credential info
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if userName is not large
// enough. The required buffer length is returned in userNameLength.
STDAPI XtfGetCredentialUserName
(
    // Input: Information about all credentials on a console
    _In_ XtfNetworkCredentials credentialInfo,
    // Input: Index of credential in the info to retrieve
    _In_ UINT32 credentialIndex,
    // Output: User name for the index
    _Out_writes_z_(*userNameLength) PWSTR userName,
    // Input/Output: Length of the user name buffer in WCHAR
    _Inout_ UINT32* userNameLength
);

// Capture Title and System debug output from all processes
// running on the console.

// This callback function is called when debug output is available.
typedef void (CALLBACK *XtfDebugStringCallback)(
    // Input: The ID of the process for this debug string
    _In_ UINT32 processId,
    // Input: The ID of the thread, Title only
    _In_ UINT32 threadId,
    // Input: The CPU group, Title only
    _In_ UINT16 cpuGroup,
    // Input: The CPU index, Title only
    _In_ UINT16 cpuIndex,
    // Input: For future use
    _In_ UINT32 level,
    // Input: For future use
    _In_ UINT32 componentId,
    // Input: Sequence number that allows you to determine the
    //        order of the debug output (there are rare cases where
    //        they may be returned in the wrong order).
    _In_ UINT32 sequenceNumber,
    // Input: For future use
    _In_ UINT64 interruptTime,
    // Input: For future use
    _In_ UINT32 flags,
    // Input: "Title" or "System"
    _In_z_ PCWSTR sourceIdentifier,
    // Input: The debug output string
    _In_z_ PCWSTR messageData,
    // Input: A pointer to an object pass into XtfCaptureOutputBegin
    _In_opt_ PVOID context);

// This callback function is called when an error is returned by the console.
typedef void (CALLBACK *XtfDebugStringErrorCallback)(
    // Input: The error that ocurred
    _In_ HRESULT errorId,
    // Input: The error message for that error
    _In_z_ PCWSTR errorMessage,
    // Input: A pointer to an object passed into XtfCaptureOutputBegin
    _In_opt_ PVOID context);

// Start capturing debug output
// XtfCaptureOutputEnd must be called to free the resources created by this call.
STDAPI XtfCaptureOutputBegin
(
    // Input: Address of the console
    _In_z_ PCWSTR address,
    // Input: Optional callback for each output debug string
    _In_opt_ XtfDebugStringCallback debugStringCallback,
    // Input: Optional callback for the errors encountered
    _In_opt_ XtfDebugStringErrorCallback debugStringErrorCallback,
    // Input: A pointer to an object that is passed into the callback functions.
    //        Allows each callback invocation to be associated with this XtfCaptureOutputBegin
    //        instance.
    _In_opt_ PVOID context,
    // Output: Handle that represents this capture session.
    //         XtfCaptureOutputEnd must be called with this handle to
    //         free resources associated with this capture session.
    _Outptr_ PHANDLE hListen
);

// Stop capture debug output
// Must be called to free resources associated with this capture session.
// Callbacks will no longer trigger after this call returns.
STDAPI XtfCaptureOutputEnd
(
    // Input: Listener handle
    _In_ HANDLE hListen
);

//
// Fast Iteration Mode support
//

// If Fast Iteration Mode is enabled. If a Game OS is running, also indicates if it supports FIM.
#define XTF_TITLESTATE_FASTITERATION_ENABLED    0x0001
#define XTF_TITLESTATE_TITLE_RUNNING            0x0002
#define XTF_TITLESTATE_TITLEOS_RUNNING          0x0004
#define XTF_TITLESTATE_TITLENETWORK_READY       0x0008
#define XTF_TITLESTATE_HAS_DONE_INITIAL_PRESENT 0x0010

// Query the state of the Game OS, Fast Iteration Mode, running Title, associate PID, and Package information.
// Returns HRESULT_FROM_WIN32(ERROR_MORE_DATA) if packageFullName, or aumid buffers are too small.
// The required buffer length is returned in packageFullNameLength, or aumidLength respectively.
STDAPI XtfGetTitleOSState
(
    // Input: Address of the console
    _In_z_ PCWSTR address,
    // Output optional: XTF_TITLESTATE_XXX states, NULL to omit
    _Out_opt_ UINT32* titleStateFlags,
    // Output optional: Process ID of the running title, if running, NULL to omit. Zero otherwise.
    _Out_opt_ UINT32* pid,
    // Output optional: Package Full Name of the running title, if XTF_TITLESTATE_TITLE_RUNNING, NULL for buffer size or omit
    _Out_writes_opt_z_(*packageFullNameLength) PWSTR packageFullName,
    // Output optional: Length of packageFullName buffer in WCHAR, NULL to omit
    _Inout_opt_ UINT32* packageFullNameLength,
    // Output optional: AUMID of the running title, if XTF_TITLESTATE_TITLE_RUNNING, NULL for buffer size or omit
    _Out_writes_opt_z_(*aumidLength) PWSTR aumid,
    // Output optional: Length of aumid buffer in WCHAR, NULL to omit
    _Inout_opt_ UINT32* aumidLength
);

// Fully terminate the Game OS, ignoring Fast Iteration Mode.
STDAPI XtfShutdownTitleOS
(
    // Input: Address of the console
    _In_z_ PCWSTR address
);

// Indicates this OS is the fallback OS which cannot be deleted or replaced.
// This flag can be returned by both XtfGetTitleOSFourPartVersion and XtfGetCachedTitleOSVersionsCallback
const UINT32 XTF_CACHED_TITLE_OS_IS_FALLBACK = 0x0001;

typedef struct FourPartVersion
{
    UINT32 MajorVersion;
    UINT32 MinorVersion;
    UINT32 BuildVersion;
    UINT32 RevisionVersion;
} FourPartVersion;

// Query the four part version information for the current Game OS. Returns a failure
// if there is no game OS running or the running game OS does not support querying
// version information.
STDAPI
XtfGetTitleOSFourPartVersion
(
    _In_z_ PCWSTR address,
    _Out_ UINT32* flags,
    _Out_ FourPartVersion* version
);

// Starts or restarts the game OS. The OS identifier can be a file or folder path or a 4 part version number.
// Specifying a 4 part version number will fail if that OS is not currently cached on the system.
//
// If a filepath is specified, it should point to either a GameOs.xvd, game.config which specifies a
// GameOs.xvd version, or a loose folder containing either a GameOs.xvd, game.config, or both.
//
// Specify null or empty string for the osIdentifier to start or restart the most recently used game OS.
STDAPI
XtfStartTitleOS
(
    _In_z_ PCWSTR address,
    _In_opt_z_ PCWSTR osIdentifier
);

// Starts or restarts the game OS by FourPartVersion
STDAPI
XtfStartTitleOSByVersion
(
    _In_z_ PCWSTR address,
    _In_ FourPartVersion version
);

// Starts or restarts the game OS based on the contents of a MicrosoftGame.config file which is stored in memory
// as a string. Flags are currently unused but reserved for future behavior changes.
//
STDAPI
XtfStartTitleOSByGameConfig
(
    _In_z_ PCWSTR address,
    _In_ UINT32 flags,
    _In_z_ PCWSTR gameconfigContents
);

// Callback for each found OS with the 4 part version and flags identifying that OS.
typedef HRESULT(CALLBACK *XtfGetCachedTitleOSVersionsCallback)(
    _In_ FourPartVersion version,
    _In_ UINT32 flags,
    _In_opt_ PVOID context);

// Gets the cached game OS versions by 4 part version numbers. Optional context is provided
// allowing each callback invocation to be associated with this XtfGetCachedTitleOSVersions instance.
// Returning a failure HRESULT in the callback will terminate enumeration immediately.
STDAPI
XtfGetCachedTitleOSVersions
(
    _In_z_ PCWSTR address,
    _In_ XtfGetCachedTitleOSVersionsCallback clientCallback,
    _In_opt_ PVOID context
);

// Adds a game OS to the OS cache. The osIdentifier should be the path on the system
// drive to the OS to be cached.
STDAPI
XtfCacheTitleOS
(
    _In_z_ PCWSTR address,
    _In_z_ PCWSTR osIdentifier
);

// Removes a game OS from the OS cache. The osIdentifier should be the 4 part version
// of the OS to be removed.
STDAPI
XtfRemoveTitleOSFromCache
(
    _In_z_ PCWSTR address,
    _In_z_ PCWSTR osIdentifier
);

// Removes a game OS from the OS cache by FourPartVersion
STDAPI
XtfRemoveTitleOSFromCacheByVersion
(
    _In_z_ PCWSTR address,
    _In_ FourPartVersion version
);

// Console states which can be waited on by XtfWaitForConsoleState
#define XTF_SYSTEM_OS_READY                  0x0001
#define XTF_TITLE_OS_READY                   0x0002
#define XTF_TITLE_PROCESS_READY              0x0004

// Spins and blocks until either the console state or states are reached or a timeout occurs
// Returns S_OK - success, 
//         ERROR_TIMEOUT - timeout
//         E_INVALIDARG - address or requested states invalid
STDAPI
XtfWaitForConsoleState(

    // Input: Address of the console
    _In_z_ PCWSTR address,

    // Input: Bitmask of the desired states
    _In_ UINT32 consoleState,

    // Input: Timeout in milliseconds before we fail and return ERROR_TIMEOUT
    _In_ const UINT32 timeoutMS
);

#endif
