---
author: sdgmiller
title: "D3D12XBOX_HISTENCIL_CONTROL (Xbox One family)"
description: "Specifies the first and second comparisons to perform."
kindex: D3D12XBOX_HISTENCIL_CONTROL
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_HISTENCIL_CONTROL (Xbox One family)  

Specifies the first and second comparisons to perform.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_HISTENCIL_CONTROL {  
    D3D12XBOX_HISTENCIL_COMPARE_STATE State0;  
    D3D12XBOX_HISTENCIL_COMPARE_STATE State1;  
} D3D12XBOX_HISTENCIL_CONTROL  
```
  
### Members  
  
*State0*  
Type: [D3D12XBOX_HISTENCIL_COMPARE_STATE](./d3d12xbox_histencil_compare_state.md)  
  
The first comparison to perform, as a **D3D12XBOX_HISTENCIL_COMPARE_STATE** structure.  
  
*State1*  
Type: [D3D12XBOX_HISTENCIL_COMPARE_STATE](./d3d12xbox_histencil_compare_state.md)  
  
The second comparison to perform, as a **D3D12XBOX_HISTENCIL_COMPARE_STATE** structure.  
  
## Remarks  
  
This structure is used by the following methods:  

* [ID3D12GraphicsCommandList::SetHiStencilControlX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_sethistencilcontrolx.md) 
* [ID3D12GraphicsCommandList::SetHiStencilStateX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_sethistencilstatex.md) 
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  


