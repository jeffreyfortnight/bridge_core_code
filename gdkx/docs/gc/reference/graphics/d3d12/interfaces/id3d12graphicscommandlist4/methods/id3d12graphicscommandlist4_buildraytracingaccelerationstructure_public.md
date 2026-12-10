---
author: sdgmiller
title: "BuildRaytracingAccelerationStructure (Xbox Series consoles)"
description: "Performs a raytracing acceleration structure build on the GPU and optionally outputs post-build information immediately after the build."
kindex: ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist4-buildraytracingaccelerationstructure.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::BuildRaytracingAccelerationStructure (Xbox Series consoles)  


Performs a raytracing acceleration structure build on the GPU and optionally outputs post-build information immediately after the build.


## Syntax

```cpp
void BuildRaytracingAccelerationStructure(
    const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC  pDesc,
    UINT NumPostbuildInfoDescs,
    const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC  pPostbuildInfoDescs
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC *

Description of the acceleration structure to build.


*NumPostbuildInfoDescs [in]*  
Type: UINT

Size of the <i>pPostbuildInfoDescs</i> array.  Set to 0 if no post-build info is needed.


*pPostbuildInfoDescs [in]*  
Type: const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC *

Optional array of descriptions for post-build info to generate describing properties of the acceleration structure that was built.


### Return value
Type: void

None.

## Remarks

This method can be called on graphics or compute command lists but not from bundles.

Post-build information can also be obtained separately from an already built acceleration structure by calling [EmitRaytracingAccelerationStructurePostbuildInfo](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).  The advantage of generating post-build info along with a build is that a barrier isn't needed in between the build completing and requesting post-build information, enabling scenarios where the app needs the post-build info right away.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList4/id3d12graphicscommandlist4.md)


