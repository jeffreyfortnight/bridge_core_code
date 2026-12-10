---
author: sdgmiller
title: "SetHiStencilControlX (Xbox One family)"
description: "Enables or disables the Hi-Stencil hardware. Provides a direct but temporary override until the next depth/stencil resource is bound to the pipeline."
kindex:
- ID3D12GraphicsCommandList::SetHiStencilControlX
- SetHiStencilControlX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetHiStencilControlX (Xbox One family)  

Enables or disables the Hi-Stencil hardware. Provides a direct but temporary override until the next depth/stencil resource is bound to the pipeline.  

## Syntax  
  
```cpp
void SetHiStencilControlX(  
         const D3D12XBOX_HISTENCIL_CONTROL* pControl  
)  
```  
  
### Parameters  
  
*pControl* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_HISTENCIL_CONTROL*](../../../structs/d3d12xbox_histencil_control.md)  
  
A pointer to a **D3D12XBOX_HISTENCIL_CONTROL** structure that specifies the parameter to use to enable, disable, or configure Hi-Stencil.  
  
### Return value

Type: void
  
## Remarks  
  
Provides a direct but temporary override until the next depth/stencil resource is bound to the pipeline. In contrast, [SetHiStencilStateX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) sets hierarchical stencil-compare states that will persist on a specified resource.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)


