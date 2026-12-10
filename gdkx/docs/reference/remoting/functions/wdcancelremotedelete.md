---
author: amccalib
title: "WdCancelRemoteDelete"
description: "Signals cancellation of the client wait for a delete operation."
kindex:
- WdCancelRemoteDelete
ms.author: andmcc
ms.topic: reference
edited: 09/11/2026
applies-to: pc-gdk
ms.date: '09/11/2026'
permissioned-type: public
---

# WdCancelRemoteDelete  

Signals cancellation of the client wait for a delete operation.  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions).

## Syntax  
  
```cpp
HRESULT WdCancelRemoteDelete(  
         _In_ WdCancellationHandle cancellationHandle  
);  
```  
  
### Parameters  
  
`_In_ cancellationHandle`  
Type: **[WdCancellationHandle](../structs/wdcancellationhandle.md)**  

The cancellation handle created by [WdCreateCancellationHandle](./wdcreatecancellationhandle.md) and passed to [WdDeleteRemoteFiles](./wddeleteremotefiles.md). Signaling this handle requests cancellation of the client wait.  

### Return value  

Type: **HRESULT**  

Returns `S_OK` if successful; otherwise, returns an error code.  

## Remarks  

Call `WdCancelRemoteDelete` from a separate thread to signal cancellation of a blocking [WdDeleteRemoteFiles](./wddeleteremotefiles.md) call. `WdCancelRemoteDelete` is a non-blocking function. If `WdDeleteRemoteFiles` observes the signal, it stops waiting and returns `S_OK` without confirming endpoint completion.  

Because observed cancellation and normal completion both return `S_OK`, a caller that may cancel can't determine the outcome from the return value alone. Track cancellation state in your own code if you need to distinguish the two â€” for example, to suppress an error message or skip a retry after a user-initiated cancel.  

Cancellation does not stop deletion already started on the endpoint, which continues independently. It does not restore items that were already deleted.  

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdDeleteRemoteFiles](./wddeleteremotefiles.md)  
- [WdCancellationHandle](../structs/wdcancellationhandle.md)  
- [WdCreateCancellationHandle](./wdcreatecancellationhandle.md)  
- [WdCloseCancellationHandle](./wdclosecancellationhandle.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  



