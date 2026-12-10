---
author: amccalib
title: "WdDeleteProgressCallback"
description: "Unused callback type for reporting item deletion progress."
kindex:
- WdDeleteProgressCallback
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdDeleteProgressCallback  

Currently unused. [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md) never invokes this callback.  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions) (declaration only).

## Syntax  
  
```cpp
typedef HRESULT (*WdDeleteProgressCallback)( 
    _In_ size_t fileProgressCount,
    _In_reads_opt_(fileProgressCount) const WdDeleteFileProgressInfo* fileUpdates,
    _In_ const WdDeleteOperationSummary* deleteUpdates,
    _In_opt_ void* context
);
```  
  
### Parameters  
  
`fileProgressCount _In_`  
Type: **size_t**  

The number of items that have progress updates since the last callback invocation.  

`fileUpdates _In_reads_opt_(fileProgressCount)`  
Type: **const [WdDeleteFileProgressInfo](../structs/wddeletefileprogressinfo.md)\***  

An array of [WdDeleteFileProgressInfo](../structs/wddeletefileprogressinfo.md) structures, one for each item with progress updates.  

`deleteUpdates _In_`  
Type: **const [WdDeleteOperationSummary](../structs/wddeleteoperationsummary.md)\***  

A summary of the overall deletion operation progress.  

`context _In_opt_`  
Type: **void\***  

The user-defined context pointer that was specified in the [WdDeleteStatusCallbacks](../structs/wddeletestatuscallbacks.md) structure.  

### Return value  

Type: **HRESULT**  

Unused. This callback is not invoked.  

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md)  
- [WdDeleteFileProgressInfo](../structs/wddeletefileprogressinfo.md)  
- [WdDeleteOperationSummary](../structs/wddeleteoperationsummary.md)  
- [WdDeleteStatusCallbacks](../structs/wddeletestatuscallbacks.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  


