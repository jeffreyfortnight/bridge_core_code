---
author: sdgmiller
title: "D3D12XBOX_WRITE_VALUE_BOP_FLAGS (Xbox One family)"
description: "Flags for controlling methods such as ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX."
kindex: D3D12XBOX_WRITE_VALUE_BOP_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WRITE_VALUE_BOP_FLAGS (Xbox One family)  

Flags for controlling GPU timestamp writebacks to the bottom of the pipe.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_WRITE_VALUE_BOP_FLAGS  : UINT  
{  
    D3D12XBOX_WRITE_VALUE_BOP_FLAG_NONE = 0x0,  
    D3D12XBOX_WRITE_VALUE_BOP_FLAG_GPU_TIMESTAMP = 0x1,  
    D3D12XBOX_WRITE_VALUE_BOP_FLAG_SYSTEM_TIMESTAMP = 0x2,  
} D3D12XBOX_WRITE_VALUE_BOP_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_WRITE_VALUE_BOP_FLAG_NONE | No flags. |  
| D3D12XBOX_WRITE_VALUE_BOP_FLAG_GPU_TIMESTAMP | Requests 64-bit GPU timestamp writebacks. This value is valid only when passed to [ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md) and [ID3D12XboxDmaCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_write64bitvaluebottomofpipex.md). |  
| D3D12XBOX_WRITE_VALUE_BOP_FLAG_SYSTEM_TIMESTAMP | Requests 64-bit system timestamp writebacks. This value is valid only when passed to [ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md) and [ID3D12XboxDmaCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_write64bitvaluebottomofpipex.md). |  
  
## Remarks  
  
The following functions use this enumeration:
  
* [Write32BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write32bitvaluebottomofpipex.md)
* [ID3D12GraphicsCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md)
* [ID3D12XboxDmaCommandList::Write64BitValueBottomOfPipeX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_write64bitvaluebottomofpipex.md)
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

