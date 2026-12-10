---
author: Timberhofmandi
title: "WdCancelRemoteCopy"
description: "Cancels an in-progress copy operation."
kindex:
- WdCancelRemoteCopy
ms.author: megankairiss
ms.topic: reference
edited: 09/11/2026
applies-to: pc-gdk
ms.date: '09/11/2026'
permissioned-type: public
---

# WdCancelRemoteCopy  

Cancels an in-progress copy operation.  

## Syntax  
  
```cpp
HRESULT WdCancelRemoteCopy(  
         _In_ WdCancellationHandle cancellationHandle  
);  
```  
  
### Parameters  
  
`_In_ cancellationHandle`  
Type: **[WdCancellationHandle](../structs/wdcancellationhandle.md)**  

The cancellation handlecreated by [WdCreateCancellationHandle](./wdcreatecancellationhandle.md) and passed to [WdRemoteCopy](./wdremotecopy.md). Signaling this handle causes the in-progress copy to be cancelled.  

### Return value  

Type: **HRESULT**  

Returns `S_OK` if successful; otherwise, returns an error code.  

## Remarks  

Call `WdCancelRemoteCopy` from a separate thread to cancel a blocking [WdRemoteCopy](./wdremotecopy.md) call. `WdCancelRemoteCopy` is a non-blocking function that signals cancellation; `WdRemoteCopy` may return `S_OK` or a failure.  

Because `WdRemoteCopy` may return either result after cancellation is observed, the return value alone doesn't indicate whether the operation was cancelled or ran to completion. Track cancellation state in your own code if you need to distinguish the two â€” for example, to suppress an error message or skip a retry after a user-initiated cancel.  

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdRemoteCopy](./wdremotecopy.md)  
- [WdCancellationHandle](../structs/wdcancellationhandle.md)  
- [WdCreateCancellationHandle](./wdcreatecancellationhandle.md)  
- [WdCloseCancellationHandle](./wdclosecancellationhandle.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  



