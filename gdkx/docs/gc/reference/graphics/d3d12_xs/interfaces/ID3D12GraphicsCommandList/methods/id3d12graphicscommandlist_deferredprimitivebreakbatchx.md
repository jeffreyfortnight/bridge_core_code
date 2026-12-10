---
author: sdgmiller
title: "DeferredPrimitiveBreakBatchX (Xbox Series consoles)"
description: "Deferred Primitive Batch Binning (DPBB) break batch event."
kindex:
- ID3D12GraphicsCommandList::DeferredPrimitiveBreakBatchX
- DPBB, ID3D12GraphicsCommandList::DeferredPrimitiveBreakBatchX
- Deferred Primitive Batch Binning, ID3D12GraphicsCommandList::DeferredPrimitiveBreakBatchX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DeferredPrimitiveBreakBatchX (Xbox Series consoles)  

Deferred Primitive Batch Binning (DPBB) break batch event.    

## Syntax  
  
```cpp
void DeferredPrimitiveBreakBatchX(  
)  
```  
  
### Parameters  
  
  
### Return value  
Type: void
  
No return value.  
  
## Remarks  
  
Used to insert a DPBB break batch event. The driver will automatically insert these events; however, if the DisableAutomaticDPBBBreakBatchEvents flag is set in the [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../../../structs/d3d12xbox_create_device_parameters_xs.md) passed during create device time then the application is responsible for inserting these events at the appropriate times.

Break batch events are required when any of the following are true.
- Any Pixel Shader changes occur.
- Render Target channel write masks are changed.
- When Render Target or Depth Stencil bind requirements are changed.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


