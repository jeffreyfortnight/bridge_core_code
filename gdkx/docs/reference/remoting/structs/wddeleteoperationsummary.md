---
author: amccalib
title: "WdDeleteOperationSummary"
description: "Unused structure for summary deletion progress."
kindex:
- WdDeleteOperationSummary
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdDeleteOperationSummary  

Currently unused. [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md) does not produce this structure.  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions) (declaration only).

## Syntax  
  
```cpp
struct WdDeleteOperationSummary
{
    uint64_t filesDeletedCount;
    uint64_t directoriesDeletedCount;
    uint64_t totalItemCount;
};
```  
  
### Members  
  
`filesDeletedCount`  
Type: **uint64_t**  

The number of files that have been successfully deleted.  

`directoriesDeletedCount`  
Type: **uint64_t**  

The number of directories that have been successfully deleted.  

`totalItemCount`  
Type: **uint64_t**  

The total number of items to delete in the entire deletion operation.  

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
- [WdDeleteFileProgressInfo](./wddeletefileprogressinfo.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  



