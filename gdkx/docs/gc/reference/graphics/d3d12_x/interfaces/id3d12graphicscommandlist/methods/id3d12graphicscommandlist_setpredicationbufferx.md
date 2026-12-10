---
author: sdgmiller
title: "SetPredicationBufferX (Xbox One family)"
description: "Sets a predication buffer for a graphics command list."
kindex:
- ID3D12GraphicsCommandList::SetPredicationBufferX
- SetPredicationBufferX
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetPredicationBufferX (Xbox One family)  

Sets a predication buffer for a graphics command list.  

## Syntax  
  
```cpp
void SetPredicationBufferX(  
         const D3D12XBOX_PREDICATION_BUFFER_VIEW* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_PREDICATION_BUFFER_VIEW*](../../../structs/d3d12xbox_predication_buffer_view.md)  
  
A pointer to a **D3D12XBOX_PREDICATION_BUFFER_VIEW** structure which sets the memory location and offset.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[AdvancePredicationX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


