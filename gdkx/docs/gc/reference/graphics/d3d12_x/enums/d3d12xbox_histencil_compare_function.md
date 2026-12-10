---
author: sdgmiller
title: "D3D12XBOX_HISTENCIL_COMPARE_FUNCTION (Xbox One family)"
description: "Specifies how to interpret the result of the COMPARE function."
kindex: D3D12XBOX_HISTENCIL_COMPARE_FUNCTION
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_HISTENCIL_COMPARE_FUNCTION (Xbox One family)  

Specifies how to interpret the result of the COMPARE function.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_HISTENCIL_COMPARE_FUNCTION
{  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_NEVER = 0x0,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_LESS = 0x1,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_EQUAL = 0x2,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_LEQUAL = 0x3,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_GREATER = 0x4,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_NOTEQUAL = 0x5,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_GEQUAL = 0x6,  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_ALWAYS = 0x7,  
} D3D12XBOX_HISTENCIL_COMPARE_FUNCTION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_NEVER | Never pass. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_LESS | Pass if left < right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_EQUAL | Pass if left == right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_LEQUAL | Pass if left <= right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_GREATER | Pass if left > right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_NOTEQUAL | Pass if left != right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_GEQUAL | Pass if left >= right. |  
| D3D12XBOX_HISTENCIL_COMPARE_FUNCTION_ALWAYS | Always pass. |  
  
## Remarks  
  
[D3D12XBOX_HISTENCIL_COMPARE_STATE](../structs/d3d12xbox_histencil_compare_state.md) uses this enumeration.

[SetHiStencilControlX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_sethistencilcontrolx.md) and [SetHiStencilStateX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_sethistencilstatex.md) use **D3D12XBOX_HISTENCIL_COMPARE_STATE** to set hierarchical stencil-compare states on a specified resource. Compare states can be persistent or non-persistent.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

