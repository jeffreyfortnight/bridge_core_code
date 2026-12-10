---
author: stanard
title: "RehydrateRaytracingAccelerationStructureBatchedX (Xbox Series consoles)"
description: "Rehydrate one or more raytracing acceleration structures using the GPU"
kindex: ID3D12GraphicsCommandList8::RehydrateRaytracingAccelerationStructureBatchedX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
permissioned-type: secret
---

# ID3D12GraphicsCommandList8::RehydrateRaytracingAccelerationStructureBatchedX (Xbox Series consoles)  

Rehydrate one or more raytracing acceleration structures using the GPU.  



## Syntax

```cpp
HRESULT RehydrateRaytracingAccelerationStructureBatchedX(
    _In_ UINT NumInputs,
    _In_reads_(NumInputs) const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* Inputs
)
```

### Parameters
*NumInputs*  
Type: UINT32

Number of build descs and number of acceleration structures to rehydrate.  


*pDescs* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC2*](../../../structs/d3d12xbox_build_raytracing_acceleration_structure_batched_desc2.md)  
  
An array of build descriptions to rehydrate on the GPU. Each description must match the original inputs used when building the acceleration structure offline.  

All of the geometry data (including vertex buffers, index buffers, transformations, etc.) must be readable from the GPU. The source acceleration structure must be readable from the CPU and GPU. The destination acceleration structure must be readable and writeable from the GPU.  

Note that scratch memory is not needed, and Inputs[n]->ScratchAccelerationStructureData should be D3D12_GPU_VIRTUAL_ADDRESS_NULL for all entries.  

If SourceAccelerationStructureData is not equal to DestAccelerationStructureData, the source copy will not be modified.  

### Return value
Type: HRESULT

Returns S_OK on success. If one or more build descriptions is invalid, returns E_INVALIDARG.  

## Remarks

Acceleration structures built with the offline driver will be dehydrated when the build flag, D3D12XBOX_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_DEHYDRATE, is provided.  

Dehydration is the process of removing all geometry data, including AABBs and replacing with highly compressible streams of zeros. The title is responsible for compressing the dehydrated acceleration structure to store on disk. When using a Deflate-based compressor such as Zlib, the data can be decompressed using DirectStorage, and the acceleration structure can be rehydrated _in place_ (no additional memory required) using this and related APIs.  

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

