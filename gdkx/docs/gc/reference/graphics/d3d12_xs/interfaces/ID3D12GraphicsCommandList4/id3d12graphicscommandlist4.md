---
author: sdgmiller
title: "ID3D12GraphicsCommandList4 (Xbox Series consoles)"
description: "Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList3."
kindex: ID3D12GraphicsCommandList4
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList4 (Xbox Series consoles)  

  
Encapsulates a list of graphics commands for rendering. This interface extends ID3D12GraphicsCommandList3.

## Syntax  
  
```cpp  
class ID3D12GraphicsCommandList4 : public ID3D12GraphicsCommandList3  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [BuildRaytracingAccelerationStructureFromCanonicalBVH](./methods/id3d12graphicscommandlist4_buildraytracingaccelerationstructurefromcanonicalbvh.md) | Allows the user to pre-build the BVH and allows the driver to lay it out in memory along with the auxiliary data. |  
| [CpuValidateResultX](./methods/id3d12graphicscommandlist4_cpuvalidateresultx.md) | This is used by XDXR to verify BVH builds on the CPU side. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


