---
author: M-Stahl
title: "AcpHalCreate"
description: "Creates an instance of the ACP interface."
kindex: AcpHalCreate
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# AcpHalCreate  

Creates an instance of the Audio Control Processor (ACP) interface.   

## Syntax  
  
```cpp
HRESULT AcpHalCreate(  
         IAcpHal** acp  
)  
```  
  
### Parameters  
  
*acp* &nbsp;&nbsp;\_Outptr\_  
Type: IAcpHal**  
  
An instance of the ACP interface.  

### Return value
Type: HRESULT
  
If the method succeeds, it returns `S_OK`. If the method fails, it returns one of the following codes (partial list):  

| Return code | Description |  
| --- | --- |
| E_OUTOFMEMORY | Memory allocation has failed. |  

## Remarks  
  
This call creates an ACP client, which can process one flowgraph at a time. If multiple flowgraphs are to be processed simultaneously, create multiple clients. 

Any contexts to be used with an ACP client must be allocated with [AcpHalAllocateShapeContexts](./acphalallocateshapecontexts.md) before calling [AcpHalCreate](./acphalcreate.md).  
  
## Requirements  
  
**Header:** acphal.h  

**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



