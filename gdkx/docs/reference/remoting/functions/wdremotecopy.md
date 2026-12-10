---
author: Timberhofmandi
title: "WdRemoteCopy"
description: "Copies files between a local PC and a remote device."
kindex:
- WdRemoteCopy
ms.author: megankairiss
ms.topic: reference
edited: 09/11/2026
applies-to: pc-gdk
ms.date: '09/11/2026'
permissioned-type: public
---

# WdRemoteCopy  

Copies files between a local PC and a remote device.  

**Introduced in:** [RIT 0.0.8-Preview](release-versions.md#release-versions).

**`CopyFrom` supported from:** [RIT 0.0.13-preview](release-versions.md#release-versions). See [Change history](#change-history).

## Syntax  
  
```cpp
HRESULT WdRemoteCopy(  
         _In_z_ const char* remoteDevice,  
         _In_z_ const char* sourcePath,  
         _In_z_ const char* destinationPath,  
         _In_opt_ const WdCopyOptions* copyOptions,  
         _In_opt_ const WdCopySearchOptions* searchOptions,  
         _In_opt_ const WdCopyStatusCallbacks* statusCallbacks,  
         _In_opt_ WdCancellationHandle cancellationHandle  
);  
```
  
### Parameters  
  
`_In_z_ remoteDevice`  
Type: **const char\***  

The hostname or IP address of the remote device (e.g., `"192.168.1.100"` or `"MyDevKit"`).  

`_In_z_ sourcePath`  
Type: **const char\***  

The source path to copy from (e.g., `"C:\\builds\\MyGame"` when copying to a remote device). This is a local path for `CopyTo` and a remote path for `CopyFrom`.  

`_In_z_ destinationPath`  
Type: **const char\***  

The destination path to copy to. For `CopyTo`, this is a remote path and can be absolute (e.g., `"D:\\Games\\MyGame"`) or relative to the common root (e.g., `"MyGame"`). For `CopyFrom`, this is a local path.  

`_In_opt_ copyOptions`  
Type: **const [WdCopyOptions](../structs/wdcopyoptions.md)\***  

Optional. Specifies the copy direction and common root alias. Pass `nullptr` to use default settings (`CopyTo`, default common root location if `destinationPath` is a relative path).  

`_In_opt_ searchOptions`  
Type: **const [WdCopySearchOptions](../structs/wdcopysearchoptions.md)\***  

Optional. Specifies file include/exclude patterns and attribute filters (e.g., `"*.exe;*.dll"` to copy only executables with `CopyTo`). For `CopyFrom`, name patterns do not restrict remote file selection. Pass `nullptr` to copy all files.  

`_In_opt_ statusCallbacks`  
Type: **const [WdCopyStatusCallbacks](../structs/wdcopystatuscallbacks.md)\***  

Optional. Specifies callback functions for receiving progress updates and diagnostic messages during the copy operation. Pass `nullptr` to receive no callbacks.  

`_In_opt_ cancellationHandle`  
Type: **[WdCancellationHandle](../structs/wdcancellationhandle.md)**  

Optional. A cancellation handle created by [WdCreateCancellationHandle](./wdcreatecancellationhandle.md) that can be passed to [WdCancelRemoteCopy](./wdcancelremotecopy.md) from a separate thread to cancel the copy operation. Pass `nullptr` if cancellation is not needed.

### Return value  

Type: **HRESULT**  

Returns `S_OK` if successful; otherwise, returns an error code.  

#### Error codes  

| Code | Value | Description | Root Cause | Troubleshooting |  
| --- | --- | --- | --- | --- |  
| E_CONNECTIONERROR | 0x8C114014 | Connection error. | Generic failure when establishing the network connection (transportâ€‘level failure), unrelated to ip address validity or remote machine name resolution | Check network connectivity, firewall rules, service availability on the remote machine; Check visibility between devices, they should be able to ping each other; Retry the connection with logging enabled. |  
| E_NAMERESOLUTIONFAILED | 0x8C114012 | Could not resolve the remote machine name. | Hostname cannot be resolved via DNS or local name resolution. | Verify hostname spelling, DNS configuration, and network connectivity.; Use IP address to isolate name resolution issues. |  
| E_INVALIDADDRESS | 0x8C114013 | Invalid address. | Incorrect, malformed or unsupported network address supplied (e.g., bad IP format, wrong IP or unsupported protocol). | Confirm the right IP address; Correct the address format and ensure it uses a IPv4 protocol |  
| E_CLIENTNOTAUTHORIZED | 0x8C114008 | Device rejected client. | The client is not on the list of trusted clients of the device. Connection attempt was started before completing the pairing process | Complete pin pairing process successfully; Execute the connection request again |  
| E_SERVERNOTAUTHORIZED | 0x8C114009 | Client rejected device. | The target device is not on the list of trusted endpoints of the client. Connection attempt was started before completing the pairing process | Complete pin pairing process successfully; Execute the connection request again |  
| E_SERVERTOOOLD | 0x8C114011 | The server version is too old for this client. | API version on the client side is newer than the endpoint version on the remote device | Update the wdEndpoint on the remote machine to a compatible version |  
| E_ADMIN_REQUIRED | 0x8C114016 | Administrator privileges required. | Endpoint is not running with elevated privileges and the operation requires Administrator level permissions | Re-run the endpoint as Administrator |  

## Remarks  

`WdRemoteCopy` is a synchronous, blocking call. It does not return until all files have been copied, the operation is cancelled via [WdCancelRemoteCopy](./wdcancelremotecopy.md), or an error occurs.  

To enable cancellation, create a [WdCancellationHandle](../structs/wdcancellationhandle.md) using [WdCreateCancellationHandle](./wdcreatecancellationhandle.md) before calling `WdRemoteCopy`, then pass it to [WdCancelRemoteCopy](./wdcancelremotecopy.md) from a separate thread. After `WdRemoteCopy` returns, close the handle with [WdCloseCancellationHandle](./wdclosecancellationhandle.md).  

Use [WdCopyDirection::CopyTo](../enums/wdcopydirection.md) to push files from the local PC to the remote device, or `CopyFrom` to pull files from the remote device to the local PC. The default direction is `CopyTo`.

The remote path is `destinationPath` for `CopyTo` and `sourcePath` for `CopyFrom`. If that path is absolute, the `commonRootAlias` in [WdCopyOptions](../structs/wdcopyoptions.md) is ignored. If it is relative, the default common root location is used unless a `commonRootAlias` is specified.  

To receive progress updates during the copy, provide a [WdCopyStatusCallbacks](../structs/wdcopystatuscallbacks.md) structure with callback function pointers.  

> [!IMPORTANT]  
> Only one `WdRemoteCopy` call may be active at a time, regardless of target device or destination path. Calling `WdRemoteCopy` while another copy is already in progress results in undefined behavior.  

`WdRemoteCopy` does not automatically retry on failure. If the operation fails due to a network interruption, the caller must re-invoke `WdRemoteCopy`. Files that were successfully copied before the failure remain on the destination â€” delta copy behavior ensures that only incomplete or missing files are re-transferred on retry. There is no timeout; the copy continues until completion, an error occurs, or it is cancelled.  

## Examples  

### Example 1: Basic file copy  

Copies a local build folder to a remote device using default settings. All files are copied with no filtering, progress reporting, or cancellation support.  

```cpp
// BasicCopy.cpp
// Copies a local build folder to a remote device.
// Build: Link against wdremoteapi.lib

#include <windows.h>
#include <stdio.h>
#include "WdRemoteIteration.h"

int main()
{
    // TODO: Replace with your remote device IP address or hostname
    const char* remoteDevice = "192.168.1.100";

    // TODO: Replace with the path to your local build output
    const char* sourcePath = "C:\\builds\\MyGame";

    // TODO: Replace with the desired folder name on the remote device.
    // Relative paths resolve against the default common root.
    const char* destinationPath = "MyGame";

    HRESULT hr = WdRemoteCopy(
        remoteDevice,
        sourcePath,
        destinationPath,
        nullptr,    // copyOptions â€” defaults to CopyTo direction, default common root
        nullptr,    // searchOptions â€” copies all files
        nullptr,    // statusCallbacks â€” no progress reporting
        nullptr);   // cancellationHandle â€” no cancellation support

    if (SUCCEEDED(hr))
    {
        printf("Copy completed successfully.\n");
    }
    else
    {
        printf("Copy failed: HRESULT 0x%08X\n", hr);
    }

    return hr;
}
```

### Example 2: Filtered copy with progress reporting  

Copies only specific file types while skipping debug artifacts and intermediate directories. A progress callback prints live transfer status to the console.  

```cpp
// FilteredCopyWithProgress.cpp
// Copies selected file types with live progress output.
// Build: Link against wdremoteapi.lib

#include <windows.h>
#include <stdio.h>
#include "WdRemoteIteration.h"

HRESULT OnProgress(
    size_t fileProgressCount,
    const WdCopyFileProgressInfo* fileUpdates,
    const WdCopyOperationSummary* summary,
    void* context)
{
    if (summary->totalByteCount > 0)
    {
        double pct = (double)summary->bytesTransferredCount
                   / summary->totalByteCount * 100.0;
        printf("\rProgress: %.1f%% (%llu/%llu files)",
               pct, summary->filesCompletedCount, summary->totalFileCount);
    }
    return S_OK;  // A failed callback HRESULT is logged, but does not abort the copy
}

int main()
{
    const char* remoteDevice = "192.168.1.100";
    const char* sourcePath   = "C:\\builds\\MyGame";
    const char* destPath     = "MyGame";

    // Only copy executables and data; skip debug symbols and temp files
    WdCopySearchOptions searchOptions = {};
    searchOptions.includeFilePattern   = "*.exe;*.dll;*.ini;*.pak";
    searchOptions.excludeFilePattern   = "*.pdb;*.log;*.tmp";
    searchOptions.excludeDirPattern    = ".vs;obj;Temp;Intermediate";
    searchOptions.includeFileAttributes = 0;  // No attribute-based include filter
    searchOptions.excludeFileAttributes = 0;  // No attribute-based exclude filter

    // Request a 500 ms progress update interval
    WdCopyStatusCallbacks callbacks = {};
    callbacks.copyFilesStatusCallback = OnProgress;
    callbacks.refreshRateMs           = 500;
    callbacks.copyErrorCallback       = nullptr;
    callbacks.context                 = nullptr;

    HRESULT hr = WdRemoteCopy(
        remoteDevice,
        sourcePath,
        destPath,
        nullptr,          // copyOptions â€” defaults
        &searchOptions,
        &callbacks,
        nullptr);         // cancellationHandle â€” no cancellation support

    printf("\n");  // Newline after carriage-return progress output

    if (SUCCEEDED(hr))
    {
        printf("Copy completed successfully.\n");
    }
    else
    {
        printf("Copy failed: HRESULT 0x%08X\n", hr);
    }

    return hr;
}
```

## Change history

| Release | Change |
| --- | --- |
| [RIT 0.0.13-preview](release-versions.md#release-versions) | Implemented `CopyFrom`. Earlier releases return `E_NOTIMPL` for this direction, even though the enum value is declared. |
| [RIT 0.0.8-Preview](release-versions.md#release-versions) | Introduced `WdRemoteCopy` with `CopyTo` support. |

## Requirements

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdCancelRemoteCopy](./wdcancelremotecopy.md)  
- [WdCancellationHandle](../structs/wdcancellationhandle.md)  
- [WdCreateCancellationHandle](./wdcreatecancellationhandle.md)  
- [WdCloseCancellationHandle](./wdclosecancellationhandle.md)  
- [WdCopyOptions](../structs/wdcopyoptions.md)  
- [WdCopySearchOptions](../structs/wdcopysearchoptions.md)  
- [WdCopyStatusCallbacks](../structs/wdcopystatuscallbacks.md)  
- [WdCopyDirection](../enums/wdcopydirection.md)  
- [XBOX PC Remote Iteration API Error Codes](../reference\remoting/error-codes.md)
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)



