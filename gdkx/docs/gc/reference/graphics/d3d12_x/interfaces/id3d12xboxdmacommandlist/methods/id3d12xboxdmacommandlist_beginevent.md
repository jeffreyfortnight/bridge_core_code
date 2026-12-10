---
author: sdgmiller
title: "ID3D12XboxDmaCommandList::BeginEvent (Xbox One family)"
description: "For internal use only."
kindex:
- ID3D12XboxDmaCommandList::BeginEvent
- BeginEvent
ms.author: mattbron
ms.topic: reference-internal
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::BeginEvent (Xbox One family)  

For internal use only.  

## Syntax  
  
```cpp
void BeginEvent(  
         UINT Metadata,  
         const void* pData,  
         UINT Size  
)  
```  
  
### Parameters  
  
*Metadata* &nbsp;&nbsp;  
Type: UINT  

  
Internal.  


*pData* &nbsp;&nbsp;\_In\_reads\_bytes\_opt\_(Size)  
Type: void*  

  
Internal.  


*Size* &nbsp;&nbsp;  
Type: UINT  

  
Internal.  


  
### Return value  
Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)

