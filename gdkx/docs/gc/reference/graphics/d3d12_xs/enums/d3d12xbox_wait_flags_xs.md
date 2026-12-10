---
author: sdgmiller
title: "D3D12XBOX_WAIT_FLAGS (Xbox Series consoles)"
description: "Flags for selecting the engine used to perform a wait."
kindex: D3D12XBOX_WAIT_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_WAIT_FLAGS (Xbox Series consoles)  

Flags for selecting the engine used to perform a wait.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_WAIT_FLAGS  : UINT  
{  
    D3D12XBOX_WAIT_FLAG_NONE = 0x0,  
    D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_PFP = 0x1,  
    D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_CE = 0x2,
} D3D12XBOX_WAIT_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_WAIT_FLAG_NONE | No flags. Performs the wait by using the Micro-Engine. |  
| D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_PFP | Performs the wait by using the Pre-Fetch Parser engine. |  
| D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_CE | Performs the wait by using the Constant engine |  
  
## Remarks  
  
The following methods use this enumeration:
  
* [Wait32BitValueX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait32bitvaluex.md)
* [ID3D12GraphicsCommandList::Wait64BitValueX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait64bitvaluex.md)
* [ID3D12XboxDmaCommandList::Wait64BitValueX](../../d3d12_x/interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_wait64bitvaluex.md)

Depending on the use case it can be important to select the correct Command Processor engine to wait on. For example ExecuteIndirect is processed simultaneously on the CE and PFP in which case if there is a data dependency required for a particular Execute Indirect then both the CE and PFP would need to wait for the dependecy to be satisfied before proceeding.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)

