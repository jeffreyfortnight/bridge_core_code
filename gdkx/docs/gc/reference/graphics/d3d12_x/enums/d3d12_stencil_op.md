---
author: sdgmiller
title: "D3D12_STENCIL_OP (Xbox One family)"
description: "Identifies the stencil operations that can be performed during depth-stencil testing."
kindex: D3D12_STENCIL_OP
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_STENCIL_OP (Xbox One family)  

Identifies the stencil operations that can be performed during depth-stencil testing.  

## Syntax  
  
```cpp
typedef enum D3D12_STENCIL_OP
{  
    D3D12_STENCIL_OP_KEEP = 1,  
    D3D12_STENCIL_OP_ZERO = 2,  
    D3D12_STENCIL_OP_REPLACE = 3,  
    D3D12_STENCIL_OP_INCR_SAT = 4,  
    D3D12_STENCIL_OP_DECR_SAT = 5,  
    D3D12_STENCIL_OP_INVERT = 6,  
    D3D12_STENCIL_OP_INCR = 7,  
    D3D12_STENCIL_OP_DECR = 8,  
    D3D12XBOX_STENCIL_OP_ONE = 9,  
    D3D12XBOX_STENCIL_OP_REPLACE_OP = 10,  
    D3D12XBOX_STENCIL_OP_AND = 11,  
    D3D12XBOX_STENCIL_OP_OR = 12,  
    D3D12XBOX_STENCIL_OP_XOR = 13,  
    D3D12XBOX_STENCIL_OP_NAND = 14,  
    D3D12XBOX_STENCIL_OP_NOR = 15,  
    D3D12XBOX_STENCIL_OP_XNOR = 16,  
} D3D12_STENCIL_OP  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_STENCIL_OP_KEEP | Keep the existing stencil data.|  
| D3D12_STENCIL_OP_ZERO | Set the stencil data to 0.|  
| D3D12_STENCIL_OP_REPLACE | Set the stencil data to the reference value set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref).|  
| D3D12_STENCIL_OP_INCR_SAT | Increment the stencil value by 1, and clamp the result.|  
| D3D12_STENCIL_OP_DECR_SAT | Decrement the stencil value by 1, and clamp the result.|  
| D3D12_STENCIL_OP_INVERT | Invert the stencil data.|  
| D3D12_STENCIL_OP_INCR | Increment the stencil value by 1, and wrap the result if necessary.|  
| D3D12_STENCIL_OP_DECR | Decrement the stencil value by 1, and wrap the result if necessary.|  
| D3D12XBOX_STENCIL_OP_ONE | Set the stencil data to 1. |  
| D3D12XBOX_STENCIL_OP_REPLACE_OP | Set the stencil data to the reference value set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_AND | Set the stencil data to the result of logical AND of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_OR | Set the stencil data to the result of logical OR of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_XOR | Set the stencil data to the result of logical XOR of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_NAND | Set the stencil data to the result of logical NAND of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_NOR | Set the stencil data to the result of logical NOR of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
| D3D12XBOX_STENCIL_OP_XNOR | Set the stencil data to the result of logical XNOR of the initial stencil value and the reference value that was set by calling [OMSetStencilRef](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetstencilref). |  
  
## Remarks  
  
The [D3D12_DEPTH_STENCILOP_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_depth_stencilop_desc) structure uses this enumeration.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

