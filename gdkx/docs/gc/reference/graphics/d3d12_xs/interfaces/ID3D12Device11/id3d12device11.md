---
author: deepabh
title: "ID3D12Device11 (Xbox Series consoles)"
description: "Represents a virtual adapter. This interface extends `ID3D12Device10`."
kindex: ID3D12Device11
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# ID3D12Device11 (Xbox Series consoles)  
  
Represents a virtual adapter. This interface extends ID3D12Device10.
  
## Syntax  
  
```cpp  
class ID3D12Device11 : public ID3D12Device10  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [CreateComponentPlacedResourceX2](./methods/id3d12device11_createcomponentplacedresourcex2.md) | Places a component of a resource (subresource). |  
| [CreatePlacedResourceX1](./methods/id3d12device11_createplacedresourcex1.md) | Places an entire resource. |  
| [EnableLiveDebuggingX](./methods/id3d12device11_enablelivedebuggingx.md) | Programmatically enables live GPU debugging on Xbox Series consoles. |
| [IsLiveDebugServerActiveX](./methods/id3d12device11_islivedebugserveractivex.md) | Allows querying if the live debug server is active on Xbox Series consoles. |  
| [ReportGpuHaltX](./methods/id3d12device11_reportgpuhaltx.md) | Reports a hang in the GPU. |  
| [RehydrateRaytracingAccelerationStructureX](./methods/id3d12device11_rehydrateraytracingaccelerationstructurex.md) | Use the CPU to rehydrate a dehydrated raytracing acceleration structure. |  
| [ValidateAccelerationStructureBuildDescCrc32X](./methods/id3d12device11_validateaccelerationstructurebuilddesccrc32x.md) | Validate a BVH Build Desc to ensure rehydration or refit will succeed. {JORDAN TO FILL OUT} |  
| [QueryBVHStatsCPUX](./methods/id3d12device11_querybvhstatscpux.md) | Use the CPU to query statistics for a BLAS that is complete and visible from the CPU. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  



