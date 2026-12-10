---
author: Timberhofmandi
title: "WdCopyDirection"
description: "Specifies the direction of a copy operation."
kindex:
- WdCopyDirection
ms.author: megankairiss
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdCopyDirection  

Specifies the direction of a copy operation.  

**Introduced in:** [RIT 0.0.8-Preview](release-versions.md#release-versions) (both enum values).

## Syntax  
  
```cpp
enum class WdCopyDirection : uint32_t 
{ 
    CopyTo = 0, 
    CopyFrom = 1 
};
```  
  
### Constants  
  
| Constant | Value | Description | Supported from |
| --- | --- | --- | --- |
| CopyTo | 0 | Copy files to the remote device. This is the default direction. | [RIT 0.0.8-Preview](release-versions.md#release-versions) |
| CopyFrom | 1 | Copy files from the remote device. | [RIT 0.0.13-preview](release-versions.md#release-versions) |

## Remarks  

This enumeration is used in the [WdCopyOptions](../structs/wdcopyoptions.md) structure to specify the direction of a [WdRemoteCopy](../functions/wdremotecopy.md) operation.

The `CopyFrom` value was declared before it was implemented. Earlier releases return `E_NOTIMPL` for this direction; see [WdRemoteCopy change history](wdremotecopy.md#change-history).

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdRemoteCopy](../functions/wdremotecopy.md)  
- [WdCopyOptions](../structs/wdcopyoptions.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  


