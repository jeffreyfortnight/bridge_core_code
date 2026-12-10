---
author: sdgmiller
title: "ID3D12Device8 (Xbox Series consoles)"
description: "Represents a virtual adapter. This interface extends `ID3D12Device7`."
kindex: ID3D12Device8
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8 (Xbox Series consoles)  
  
Represents a virtual adapter. This interface extends [ID3D12Device7](../ID3D12Device7/id3d12device7.md).  
  
## Syntax  
  
```cpp  
class ID3D12Device8 : public ID3D12Device7  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [AddBlobToGpuHangDumpX](./methods/id3d12device8_addblobtogpuhangdumpx.md) | Adds a memory blob and metadata to the hang dump (.hix) file. Call this function only from the [D3D12XBOX_HANGBEGINCALLBACK](../../../d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx.md) function when the GPU is hung. |  
| [CreateCommittedResource2](./methods/id3d12device8_createcommittedresource2.md) | Creates both a resource and a heap, such that the heap is big enough to contain the entire resource, and the resource is mapped to the heap. |  
| [CreateMinMipShaderResourceViewX](./methods/id3d12device8_createminmipshaderresourceviewx.md) | Creates a MinMip map shader resource view given a targeted resource (or desc) combined with a MinMip resource. |  
| [CreatePlacedResource1](./methods/id3d12device8_createplacedresource1.md) | Creates a placed resource. |  
| [CreateSamplerFeedbackUnorderedAccessView](./methods/id3d12device8_createsamplerfeedbackunorderedaccessview.md) | Creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource. |  
| [CreateSamplerFeedbackUnorderedAccessViewX](./methods/id3d12device8_createsamplerfeedbackunorderedaccessviewx.md) | Creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource. |  
| [DeserializeStateObjectX](./methods/id3d12device8_deserializestateobjectx.md) | Deserializes a raytracing pipeline state object (RTPSO) from a serialized RTPSO created by `SerializeStateObjectX`. |  
| [GetCopyableFootprints1](./methods/id3d12device8_getcopyablefootprints1.md) | Gets a resource layout that can be copied. |  
| [GetRaytracingAccelerationStructurePrebuildInfoX](./methods/id3d12device8_getraytracingaccelerationstructureprebuildinfox.md) | Queries the driver for resource requirements to build an acceleration structure. |  
| [GetResourceAllocationInfo2](./methods/id3d12device8_getresourceallocationinfo2.md) | Gets the size and alignment of memory required for a collection of resources on this adapter. |  
| [GetShaderResourceViewPRTLODIndexX](./methods/id3d12device8_getshaderresourceviewprtlodindexx.md) | Returns the PRT LOD counter ID associated with this shader resource view, if PRT LOD tracking is enabled. |  
| [SerializeStateObjectX](./methods/id3d12device8_serializestateobjectx.md) | Creates a serialize RTPSO that can be saved to disk and reloaded with DeserializeStateObjectX. |  
| [SetCompileTimeShaderPdbPathX](./methods/id3d12device8_setcompiletimeshaderpdbpathx.md) | Used to specify the path where the driver saves the Raytracing PSO PDBs. |  
| [SetShaderRecompileCallbackX](./methods/id3d12device8_setshaderrecompilecallbackx.md) | Sets a callback to be invoked when the driver recompiles one or more shader stages for a pipeline state object. |  
| [SetShaderResourceViewPRTLODIndexX](./methods/id3d12device8_setshaderresourceviewprtlodindexx.md) | Sets and enables the PRT LOD counter ID associated with this shader resource view, or disables PRT LOD tracking for this shader resource view. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


