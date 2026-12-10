---
author: sdgmiller
title: "D3D12XBOX_PRESENT_DESC_TYPE (Xbox One family)"
description: "Provides identifiers for the type of an extended presentation description."
kindex: D3D12XBOX_PRESENT_DESC_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_DESC_TYPE (Xbox One family)  

Provides identifiers for the type of an extended presentation description.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PRESENT_DESC_TYPE
{
    D3D12XBOX_PRESENT_DESC_TYPE_NONE = 0x0,
    D3D12XBOX_PRESENT_DESC_TYPE_TITLE_PERFORMANCE_OVERLAY = 0x1,
} D3D12XBOX_PRESENT_DESC_TYPE;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PRESENT_DESC_TYPE_NONE | No extended present desc information. |  
| D3D12XBOX_PRESENT_DESC_TYPE_TITLE_PERFORMANCE_OVERLAY | Title Performance Overlay extended present information [D3D12XBOX_PRESENT_DESC_TITLE_PERFORMANCE_OVERLAY](../structs/d3d12xbox_present_desc_title_performance_overlay.md). |  
  
## Remarks

`D3D12XBOX_PRESENT_DESC_TYPE` specifies the types of the present extended descs in the [D3D12XBOX_PRESENT_PARAMETERS](../structs/d3d12xbox_present_parameters.md).  
  
## Requirements  
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md)  
[D3D12XBOX_PRESENT_DESC](../structs/d3d12xbox_present_desc.md)  

