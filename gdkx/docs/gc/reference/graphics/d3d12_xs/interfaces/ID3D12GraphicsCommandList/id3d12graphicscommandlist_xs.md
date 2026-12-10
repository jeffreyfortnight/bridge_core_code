---
author: sdgmiller
title: "ID3D12GraphicsCommandList (Xbox Series consoles)"
description: "Encapsulates a list of graphics commands for rendering."
kindex: ID3D12GraphicsCommandList
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList (Xbox Series consoles)  

  
Encapsulates a list of graphics commands for rendering.

## Syntax  
  
```cpp  
class ID3D12GraphicsCommandList : public ID3D12CommandList  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ID3D12GraphicsCommandList::ClearRenderTargetView](./methods/id3d12graphicscommandlist_clearrendertargetview_xs.md) | Sets all the elements in a render target to one value. |  
| [DeferredPrimitiveBreakBatchX](./methods/id3d12graphicscommandlist_deferredprimitivebreakbatchx.md) | Deferred Primitive Batch Binning (DPBB) break batch event. |  
| [DispatchMeshX](./methods/id3d12graphicscommandlist_dispatchmeshx.md) | An extension method to allow for a finer control of the Mesh Shader launches. |  
| [DriverHintX](./methods/id3d12graphicscommandlist_driverhintx.md) | Sets a driver hint |  
| [SetDeferredPrimitiveBatchBinningX](./methods/id3d12graphicscommandlist_setdeferredprimitivebatchbinningx.md) | Sets the Deferred Primitive Batch Binning (DPBB) state. |  
| [SetGraphicsShaderLimitsX](./methods/id3d12graphicscommandlist_setgraphicsshaderlimitsx_xs.md) | Sets the graphics shader limits for vertex, domain, geometry, and pixel shaders. Some of the limits are the active shader units, the maximum number of simultaneous waves, and the maximum number of waves that allow CU locking. |  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


