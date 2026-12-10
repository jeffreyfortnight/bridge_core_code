---
author: sdgmiller
title: "D3D12_RESOURCE_DESC1"
description: "Describes a resource, such as a texture, including a mip region. This structure is used in several methods."
kindex: D3D12_RESOURCE_DESC1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 586165cc8a117fdce141de4c8a3b4bb8be9d7cae
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_desc1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_DESC1


Describes a resource, such as a texture, including a mip region. This structure is used in several methods.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_DESC1
{
    D3D12_RESOURCE_DIMENSION Dimension;
    UINT64 Alignment;
    UINT64 Width;
    UINT Height;
    UINT16 DepthOrArraySize;
    UINT16 MipLevels;
    DXGI_FORMAT Format;
    DXGI_SAMPLE_DESC SampleDesc;
    D3D12_TEXTURE_LAYOUT Layout;
    D3D12_RESOURCE_FLAGS Flags;
    D3D12_MIP_REGION SamplerFeedbackMipRegion;
} D3D12_RESOURCE_DESC1
```

### Members
*Dimension*  
Type: D3D12_RESOURCE_DIMENSION

One member of [D3D12_RESOURCE_DIMENSION](../../d3d12_x/enums/d3d12_resource_dimension.md), specifying the dimensions of the resource (for example, D3D12_RESOURCE_DIMENSION_TEXTURE1D), or whether it is a buffer ((D3D12_RESOURCE_DIMENSION_BUFFER).


*Alignment*  
Type: UINT64

Specifies the alignment.


*Width*  
Type: UINT64

Specifies the width of the resource.


*Height*  
Type: UINT

Specifies the height of the resource.


*DepthOrArraySize*  
Type: UINT16

Specifies the depth of the resource, if it is 3D, or the array size if it is an array of 1D or 2D resources.


*MipLevels*  
Type: UINT16

Specifies the number of MIP levels.


*Format*  
Type: DXGI_FORMAT

Specifies one member of [DXGI_FORMAT](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format).


*SampleDesc*  
Type: DXGI_SAMPLE_DESC

Specifies a [DXGI_SAMPLE_DESC](https://learn.microsoft.com/windows/win32/api/dxgicommon/ns-dxgicommon-dxgi_sample_desc) structure.


*Layout*  
Type: D3D12_TEXTURE_LAYOUT

Specifies one member of [D3D12_TEXTURE_LAYOUT](../../d3d12_x/enums/d3d12_texture_layout.md).


*Flags*  
Type: D3D12_RESOURCE_FLAGS

Bitwise-OR'd flags, as [D3D12_RESOURCE_FLAGS](../../d3d12_x/enums/d3d12_resource_flags.md) enumeration constants.


*SamplerFeedbackMipRegion*  
Type: D3D12_MIP_REGION

A [D3D12_MIP_REGION](../../d3d12_xs/structs/d3d12_mip_region.md) struct.


## Remarks

For remarks, see [D3D12_RESOURCE_DESC1](./d3d12_resource_desc_public.md).

## Requirements

**Header:** d3d12_x.h  
**Library:** d3d12_x.lib  
**Supported Platforms**: Xbox One family

## See Also

* [Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)

* [Sampler feedback specification](https://microsoft.github.io/DirectX-Specs/d3d/SamplerFeedback.html)

