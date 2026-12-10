---
author: amccalib
title: "WdDeleteFileProgressInfo"
description: "Unused structure for individual-item deletion progress."
kindex:
- WdDeleteFileProgressInfo
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdDeleteFileProgressInfo  

Currently unused. [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md) does not produce this structure.  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions) (declaration only).

## Syntax  
  
```cpp
struct WdDeleteFileProgressInfo
{
    const char* relativeFilePath;
    const char* folderPath;
};
```  
  
### Members  
  
`relativeFilePath`  
Type: **const char\***  

The file or directory path being deleted, relative to the root of the folder path being deleted from (UTF-8).  

`folderPath`  
Type: **const char\***  

The root folder path from which items are being deleted (UTF-8).  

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
- [WdDeleteOperationSummary](./wddeleteoperationsummary.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  



