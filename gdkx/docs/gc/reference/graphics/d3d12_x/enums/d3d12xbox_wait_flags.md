---
author: sdgmiller
title: "D3D12XBOX_WAIT_FLAGS (Xbox One family)"
description: "Flags for selecting the engine used to perform a wait."
kindex: D3D12XBOX_WAIT_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WAIT_FLAGS (Xbox One family)  

Flags for selecting the engine used to perform a wait.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_WAIT_FLAGS  : UINT  
{  
    D3D12XBOX_WAIT_FLAG_NONE = 0x0,  
    D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_PFP = 0x1,  
} D3D12XBOX_WAIT_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_WAIT_FLAG_NONE | No flags. Performs the wait by using the Micro-Engine. |  
| D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_PFP | Performs the wait by using the Pre-Fetch Parser engine. |  
  
## Remarks  
  
The following methods use this enumeration:
  
* [Wait32BitValueX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait32bitvaluex.md)
* [ID3D12GraphicsCommandList::Wait64BitValueX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait64bitvaluex.md)
* [ID3D12XboxDmaCommandList::Wait64BitValueX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_wait64bitvaluex.md)
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

