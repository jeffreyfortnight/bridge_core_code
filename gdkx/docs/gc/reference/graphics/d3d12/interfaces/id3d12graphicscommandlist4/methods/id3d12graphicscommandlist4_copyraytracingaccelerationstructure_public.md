---
author: sdgmiller
title: "CopyRaytracingAccelerationStructure (Xbox Series consoles)"
description: "Copies a source acceleration structure to destination memory while applying the specified transformation."
kindex: ID3D12GraphicsCommandList4::CopyRaytracingAccelerationStructure
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-copyraytracingaccelerationstructure.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::CopyRaytracingAccelerationStructure (Xbox Series consoles)  


Copies a source acceleration structure to destination memory while applying the specified transformation.


## Syntax

```cpp
void CopyRaytracingAccelerationStructure(
    D3D12_GPU_VIRTUAL_ADDRESS DestAccelerationStructureData,
    D3D12_GPU_VIRTUAL_ADDRESS SourceAccelerationStructureData,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE Mode
)
```

### Parameters
*DestAccelerationStructureData [in]*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The destination memory. The required size can be discovered by calling [EmitRaytracingAccelerationStructurePostbuildInfo](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) beforehand, if necessary for the specified <i>Mode</i>.

The destination start address must be aligned to 256 bytes, defined as [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), regardless of the specified <i>Mode</i>.

The destination memory range cannot overlap source. Otherwise, results are undefined.

The resource state that the memory pointed to must be in depends on the <i>Mode</i> parameter. For more information, see [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE](../../../enums/d3d12_raytracing_acceleration_structure_copy_mode_public.md).


*SourceAccelerationStructureData [in]*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The address of the acceleration structure or other type of data to copy/transform based on the specified <i>Mode</i>.  The data remains unchanged and usable.  The operation only copies the data  pointed to by <i>SourceAccelerationStructureData</i> and not any other data, such as acceleration structures, that the source data may point to.  For example, in the case of a top-level acceleration structure, any bottom-level acceleration structures that it points to are not copied in the operation.

The source memory must be aligned to 256 bytes, defined as [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), regardless of the specified <i>Mode</i>.

The resource state that the memory pointed to must be in depends on the <i>Mode</i> parameter. For more information, see [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE](../../../enums/d3d12_raytracing_acceleration_structure_copy_mode_public.md).


*Mode [in]*  
Type: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE

The type of copy operation to perform. For more information, see [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE](../../../enums/d3d12_raytracing_acceleration_structure_copy_mode_public.md).


### Return value
Type: void

None.

## Remarks

Since raytracing acceleration structures may contain internal pointers and have a device dependent opaque layout, copying them around or otherwise manipulating them requires a dedicated API so that drivers can handle the requested operation.

This method can be called from graphics or compute command lists but not from bundles.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)


