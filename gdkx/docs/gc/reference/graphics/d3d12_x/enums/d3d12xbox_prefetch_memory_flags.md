---
author: sdgmiller
title: "D3D12XBOX_PREFETCH_MEMORY_FLAGS (Xbox One family)"
description: "Provides flags for controlling prefetch memory operations."
kindex: D3D12XBOX_PREFETCH_MEMORY_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PREFETCH_MEMORY_FLAGS (Xbox One family)  

Provides flags for controlling prefetch memory operations.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PREFETCH_MEMORY_FLAGS
{  
    D3D12XBOX_PREFETCH_MEMORY_FLAG_NONE = 0,  
    D3D12XBOX_PREFETCH_MEMORY_FLAG_USE_PFP = 0x1
} D3D12XBOX_PREFETCH_MEMORY_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PREFETCH_MEMORY_FLAG_NONE | Prefetch memory using the default settings, using the ME engine of the command processor. |  
| D3D12XBOX_PREFETCH_MEMORY_FLAG_USE_PFP | Prefetch memory using the PFP engine of the command processor. This option is only valid on graphics type (D3D12_COMMAND_LIST_TYPE_DIRECT) command lists. |  

## Remarks  
  
`D3D12XBOX_PREFETCH_MEMORY_FLAGS` provides flags for controlling prefetch memory operations.  

This enumeration is used by the following functions:

* [PrefetchMemoryX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_prefetchmemoryx.md)
* [PrefetchPipelineStateX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_prefetchpipelinestatex.md)

For information about prefetch memory operations, see [PrefetchMemoryX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_prefetchmemoryx.md).

## Requirements
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

