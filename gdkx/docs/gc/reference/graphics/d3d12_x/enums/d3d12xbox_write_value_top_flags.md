---
author: sdgmiller
title: "D3D12XBOX_WRITE_VALUE_TOP_FLAGS (Xbox One family)"
description: "Flags that control GPU timestamp writebacks to Top Of Pipe."
kindex: D3D12XBOX_WRITE_VALUE_TOP_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WRITE_VALUE_TOP_FLAGS (Xbox One family)  

Flags that control GPU timestamp writebacks to Top Of Pipe.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_WRITE_VALUE_TOP_FLAGS  : UINT  
{  
    D3D12XBOX_WRITE_VALUE_TOP_FLAG_NONE = 0x0,  
    D3D12XBOX_WRITE_VALUE_TOP_FLAG_WAIT_FOR_WRITE_CONFIRM = 0x1,  
    D3D12XBOX_WRITE_VALUE_TOP_FLAG_SELECT_ENGINE_PFP = 0x2,  
    D3D12XBOX_WRITE_VALUE_TOP_FLAG_GPU_TIMESTAMP = 0x4,  
    D3D12XBOX_WRITE_VALUE_TOP_FLAG_SYSTEM_TIMESTAMP = 0x8,  
} D3D12XBOX_WRITE_VALUE_TOP_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_WRITE_VALUE_TOP_FLAG_NONE | No flags. |  
| D3D12XBOX_WRITE_VALUE_TOP_FLAG_WAIT_FOR_WRITE_CONFIRM | Wait for the outstanding write to memory to be confirmed as completed before writing the value. |  
| D3D12XBOX_WRITE_VALUE_TOP_FLAG_SELECT_ENGINE_PFP | Write the value from the prefetch-parser engine, which writes the value sooner than the default engine. |  
| D3D12XBOX_WRITE_VALUE_TOP_FLAG_GPU_TIMESTAMP | Requests 64-bit GPU timestamp writebacks. This value is valid only when passed to [Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md). |  
| D3D12XBOX_WRITE_VALUE_TOP_FLAG_SYSTEM_TIMESTAMP | Requests 64-bit system timestamp writebacks. This value is valid only when passed to [Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md). |  

## Remarks  
  
The following functions use this enumeration:
  
* [Write32BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write32bitvaluebottomofpipex.md)
* [Write64BitValueBottomOfPipeX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_write64bitvaluebottomofpipex.md)

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
 

