---
author: sdgmiller
title: "ExecuteCommandListsX (Xbox One family)"
description: "Not implemented at this time."
kindex:
- ID3D12GraphicsCommandList::ExecuteCommandListsX
- ExecuteCommandListsX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ExecuteCommandListsX (Xbox One family)  

Not implemented at this time.  

## Syntax  
  
```cpp
void ExecuteCommandListsX(  
         UINT Count,  
         ID3D12CommandList* ppCommandLists,  
         UINT* ppPredicationBufferOffsets  
)  
```  
  
### Parameters  
  
*Count* &nbsp;&nbsp;\_In\_  
Type: UINT  

Not currently implemented.

*ppCommandLists* &nbsp;&nbsp;\_In\_reads\_(Count)  
Type: ID3D12CommandList*  

Not currently implemented.

*ppPredicationBufferOffsets* &nbsp;&nbsp;\_In\_reads\_(Count)  
Type: UINT*  

Not currently implemented.
  
### Return value

Type: void
  
None.

## Requirements  
  
**Header:** d3d12_x.h
  
***Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

