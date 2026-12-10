---
author: M-Stahl
title: "AcpHalReleaseShapeContexts"
description: "Releases SHAPE and XMA context arrays."
kindex: AcpHalReleaseShapeContexts
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# AcpHalReleaseShapeContexts  

Releases context arrays for the Scalable Hardware Audio Processing Engine (SHAPE) and Xbox Media Audio (XMA).   

## Syntax  
  
```cpp
HRESULT AcpHalReleaseShapeContexts(  
)  
```  

### Parameters  

None.
  
### Return value
Type: HRESULT
  
If the method succeeds, it returns `S_OK`. If the method fails, it returns one of the following codes (partial list):

| Return code | Description |  
| --- | --- |  
| ACP_E_NOT_ALLOCATED | The context arrays have not been allocated. |  
  
## Remarks  
  
Call this method to release Audio Control Processor (ACP) contexts that you created by calling [AcpHalAllocateShapeContexts](./acphalallocateshapecontexts.md).

All ACP and SHAPE resources (context arrays in particular) are shared among all clients. The clients must coordinate the allocation and sharing of those resources.

## Requirements  
  
**Header:** acphal.h  
  
**Library:** acphal.lib  

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[AcpHalAllocateShapeContexts](./acphalallocateshapecontexts.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



