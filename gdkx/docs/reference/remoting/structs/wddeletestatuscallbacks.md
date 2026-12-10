---
author: amccalib
title: "WdDeleteStatusCallbacks"
description: "Contains unused callback function pointers and settings for delete status updates."
kindex:
- WdDeleteStatusCallbacks
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdDeleteStatusCallbacks  

Contains callback function pointers and settings that are currently ignored by [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md).  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions) (declaration only).

## Syntax  
  
```cpp
struct WdDeleteStatusCallbacks
{
    WdDeleteProgressCallback deleteProgressCallback;
    uint32_t refreshRateMs;
    WdDeleteErrorCallback deleteErrorCallback;
    void* context;
};
```  
  
### Members  
  
`deleteProgressCallback`  
Type: **[WdDeleteProgressCallback](../callbacks/wddeleteprogresscallback.md)**  

Unused; never invoked.  

`refreshRateMs`  
Type: **uint32_t**  

Unused; no progress reporting.  

`deleteErrorCallback`  
Type: **[WdDeleteErrorCallback](../callbacks/wddeleteerrorcallback.md)**  

Unused; never invoked.  

`context`  
Type: **void\***  

Unused.  

## Remarks  

Pass `nullptr` for the `statusCallbacks` parameter of [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md). No progress or error callbacks are invoked.  

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md)  
- [WdDeleteProgressCallback](../callbacks/wddeleteprogresscallback.md)  
- [WdDeleteErrorCallback](../callbacks/wddeleteerrorcallback.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  


