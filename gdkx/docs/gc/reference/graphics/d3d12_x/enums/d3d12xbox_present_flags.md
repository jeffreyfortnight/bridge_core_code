---
author: sdgmiller
title: "D3D12XBOX_PRESENT_FLAGS (Xbox One family)"
description: "Specifies the presentation options that PresentX uses to display resources.."
kindex: D3D12XBOX_PRESENT_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_FLAGS (Xbox One family)  

Specifies the presentation options that [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) uses to display resources.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PRESENT_FLAGS
{
    D3D12XBOX_PRESENT_FLAG_NONE                                     = 0x0,
    D3D12XBOX_PRESENT_FLAG_IMMEDIATE                                = 0x1,
    D3D12XBOX_PRESENT_FLAG_DO_NOT_WAIT                              = 0x2,
    D3D12XBOX_PRESENT_FLAG_PERSIST                                  = 0x4,
    D3D12XBOX_PRESENT_FLAG_DISABLE_VARIABLE_REFRESH_RATE            = 0x8,
} D3D12XBOX_PRESENT_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PRESENT_FLAG_NONE | No options are specified. |  
| D3D12XBOX_PRESENT_FLAG_IMMEDIATE | Override the established frame-interval directive, and flip the presented resources to the display immediately. An immediate flip is applied to the presentation after all entries already present in the queue are processed. For example, if a pending call to [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) is deferred to a future VBLANK according to its interval and period, then it's not converted into an immediate flip. The immediate override is also applied to the origin of the frame interval that follows the [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). After the presented resources are flipped to the display, a new frame interval is begun and its origin is signaled immediately. |
| D3D12XBOX_PRESENT_FLAG_DO_NOT_WAIT | Direct the [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) call to return immediately, with *DXGI_ERROR_WAS_STILL_DRAWING*, instead of blocking until the resources have completed their earlier presentation directive. This directive is applied if the established frame period exceeds the number of resources in the swap pool; this ensures that the resources referenced in a [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) are already queued or being actively scanned for display.  |  
| D3D12XBOX_PRESENT_FLAG_PERSIST | Persist the presented resources on the display after releasing the device on shutdown. Swap resources can be safely deallocated after they are persisted in presentation and flipped to the display. |  
| D3D12XBOX_PRESENT_FLAG_DISABLE_VARIABLE_REFRESH_RATE | Override the usage of the variable refresh rate to fall back to a VBLANK-synchronized flip. |  

## Remarks  
  
`D3D12XBOX_PRESENT_FLAGS` specifies the presentation options that [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) uses to display resources. 
[D3D12XBOX_PRESENT_PARAMETERS](../structs/d3d12xbox_present_parameters.md) uses this enumeration. 
For information about PresentX, see [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md).

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

