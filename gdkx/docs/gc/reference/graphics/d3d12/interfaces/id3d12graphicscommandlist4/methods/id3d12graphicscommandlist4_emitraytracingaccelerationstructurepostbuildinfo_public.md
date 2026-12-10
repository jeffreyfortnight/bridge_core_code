---
author: sdgmiller
title: "EmitRaytracingAccelerationStructurePostbuildInfo (Xbox Series consoles)"
description: "Emits post-build properties for a set of acceleration structures. This enables applications to know the output resource requirements for performing acceleration structure operations via ID3D12GraphicsCommandList4::CopyRaytracingAccelerationStructure."
kindex: ID3D12GraphicsCommandList4::EmitRaytracingAccelerationStructurePostbuildInfo
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b883c1da09ccef7695b4773dfdea857594504980
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-emitraytracingaccelerationstructurepostbuildinfo.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::EmitRaytracingAccelerationStructurePostbuildInfo (Xbox Series consoles)  


Emits post-build properties for a set of acceleration structures. This enables applications to know the output resource requirements for performing acceleration structure operations via [ID3D12GraphicsCommandList4::CopyRaytracingAccelerationStructure](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).


## Syntax

```cpp
void EmitRaytracingAccelerationStructurePostbuildInfo(
    const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC  pDesc,
    UINT NumSourceAccelerationStructures,
    const D3D12_GPU_VIRTUAL_ADDRESS  pSourceAccelerationStructureData
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC *

A [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC](../../../structs/d3d12_raytracing_acceleration_structure_postbuild_info_desc_public.md) object describing post-build information to generate.


*NumSourceAccelerationStructures [in]*  
Type: UINT

Number of pointers to acceleration structure GPU virtual addresses pointed to by <i>pSourceAccelerationStructureData</i>.  This number also affects the destination (output), which will be a contiguous array of <b>NumSourceAccelerationStructures</b> output structures, where the type of the structures depends on <i>InfoType</i> field of the supplied in the <i>pDesc</i> description.


*pSourceAccelerationStructureData [in]*  
Type: const D3D12_GPU_VIRTUAL_ADDRESS *

Pointer to array of GPU virtual addresses of size <i>NumSourceAccelerationStructures</i>.

The address must be aligned to 256 bytes, defined as [D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).

The memory pointed to must be in state [D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md).


### Return value
Type: void

None.

## Remarks

This method can be called from graphics or compute command lists but not from bundles.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)


