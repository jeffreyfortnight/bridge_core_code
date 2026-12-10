---
author: amccalib
title: "WdDeleteErrorCallback"
description: "Unused callback type for reporting delete errors and warnings."
kindex:
- WdDeleteErrorCallback
ms.author: andmcc
ms.topic: reference
edited: 09/10/2026
applies-to: pc-gdk
ms.date: '09/10/2026'
permissioned-type: public
---

# WdDeleteErrorCallback  

Currently unused. [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md) never invokes this callback.  

**Introduced in:** [RIT 0.0.13-preview](release-versions.md#release-versions) (declaration only).

## Syntax  
  
```cpp
typedef HRESULT (*WdDeleteErrorCallback)( 
    _In_ WdCopyErrorSeverity severity,
    _In_z_ const char* message,
    _In_ HRESULT error,
    _In_opt_ void* context
);
```  
  
### Parameters  
  
`severity _In_`  
Type: **[WdCopyErrorSeverity](../enums/wdcopyerrorseverity.md)**  

The severity of the message (Warning or Error).  

`message _In_z_`  
Type: **const char\***  

A null-terminated string containing the diagnostic message.  

`error _In_`  
Type: **HRESULT**  

The HRESULT error code associated with the message. `S_OK` for warning messages.  

`context _In_opt_`  
Type: **void\***  

The user-defined context pointer that was specified in the [WdDeleteStatusCallbacks](../structs/wddeletestatuscallbacks.md) structure.  

### Return value  

Type: **HRESULT**  

Unused. This callback is not invoked.  

## Remarks  

This callback type uses the same [WdCopyErrorSeverity](../enums/wdcopyerrorseverity.md) enumeration as the copy error callback.  

## Requirements  

| Requirement | Value |  
| --- | --- |  
| **Header** | WdRemoteIteration.h |  
| **Library** | wdremoteapi.lib |  
| **Supported OS** | Windows 11 and later |  
| **Supported architectures** | x64, ARM64 |  

## See also  

- [WdDeleteRemoteFiles](../functions/wddeleteremotefiles.md)  
- [WdCopyErrorSeverity](../enums/wdcopyerrorseverity.md)  
- [WdDeleteStatusCallbacks](../structs/wddeletestatuscallbacks.md)  
- [XBOX PC Remote Iteration API](../reference\remoting/remoteiteration_members.md)  


