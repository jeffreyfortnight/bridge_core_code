---
author: sdgmiller
title: "SetHiStencilStateX (Xbox One family)"
description: "Sets hierarchical stencil-compare states that will persist on a specified resource."
kindex:
- ID3D12GraphicsCommandList::SetHiStencilStateX
- SetHiStencilStateX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetHiStencilStateX (Xbox One family)  

Sets hierarchical stencil-compare states that persist on a specified resource.  

## Syntax  
  
```cpp
void SetHiStencilStateX(  
         ID3D12Resource* pResource,  
         const D3D12XBOX_HISTENCIL_CONTROL* pControl  
)  
```  
  
### Parameters  
  
*pResource* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  
  
The resource as a pointer to **ID3D12Resource**.  

*pControl* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_HISTENCIL_CONTROL*](../../../structs/d3d12xbox_histencil_control.md)  
  
A pointer to a **D3D12XBOX_HISTENCIL_CONTROL** stencil state-control structure.  
  
### Return value  
Type: void
  
## Remarks  
  
**SetHiStencilStateX** is an Xbox One extension for graphics command lists. **SetHiStencilStateX** sets hierarchical stencil-compare states that persist on a specified resource. In contrast, [SetHiStencilControlX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) provides a direct but temporary override until the next depth/stencil resource is bound to the pipeline.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)


