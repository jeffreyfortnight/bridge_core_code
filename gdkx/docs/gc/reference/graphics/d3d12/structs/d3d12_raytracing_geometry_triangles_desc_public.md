---
author: sdgmiller
title: "D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC (Xbox Series consoles)"
description: "Describes a set of triangles used as raytracing geometry. The geometry pointed to by this struct are always in triangle list form, indexed or non-indexed. Triangle strips are not supported."
kindex: D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: cf7072f4b78f147b89e3883842876f656daea604
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_geometry_triangles_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC (Xbox Series consoles)  


Describes a set of triangles used as raytracing geometry. The geometry pointed to by this struct are always in triangle list form, indexed or non-indexed. Triangle strips are not supported.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC
{
    D3D12_GPU_VIRTUAL_ADDRESS Transform3x4;
    DXGI_FORMAT IndexFormat;
    DXGI_FORMAT VertexFormat;
    UINT IndexCount;
    UINT VertexCount;
    D3D12_GPU_VIRTUAL_ADDRESS IndexBuffer;
    D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE VertexBuffer;
} D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC
```

### Members
*Transform3x4*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

Address of a 3x4 affine transform matrix in row-major layout to be applied to the vertices in the <i>VertexBuffer</i> during an acceleration structure build.  The contents of <i>VertexBuffer</i> are not modified.  If a 2D vertex format is used, the transformation is applied with the third vertex component assumed to be zero.

If <i>Transform3x4</i> is NULL the vertices will not be transformed. Using <i>Transform3x4</i> may result in increased computation and/or memory requirements for the acceleration structure build.


The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).  The address must be aligned to 16 bytes, defined as [D3D12_RAYTRACING_TRANSFORM3X4_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).


*IndexFormat*  
Type: DXGI_FORMAT

Format of the indices in the <i>IndexBuffer</i>.  Must be one of the following:

<ul>
<li><b>DXGI_FORMAT_UNKNOWN</b> - when IndexBuffer is NULL</li>
<li><b>DXGI_FORMAT_R32_UINT</b></li>
<li><b>DXGI_FORMAT_R16_UINT</b></li>
</ul>


*VertexFormat*  
Type: DXGI_FORMAT

Format of the vertices in <i>VertexBuffer</i>.  Must be one of the following:

<ul>
<li><b>DXGI_FORMAT_R32G32_FLOAT</b> - third component is assumed 0</li>
<li><b>DXGI_FORMAT_R32G32B32_FLOAT</b></li>
<li><b>DXGI_FORMAT_R16G16_FLOAT</b> - third component is assumed 0</li>
<li><b>DXGI_FORMAT_R16G16B16A16_FLOAT</b>  - A16 component is ignored, other data can be packed there, such as setting vertex stride to 6 bytes.</li>
<li><b>DXGI_FORMAT_R16G16_SNORM</b>  - third component is assumed 0</li>
<li><b>DXGI_FORMAT_R16G16B16A16_SNORM</b>   - A16 component is ignored, other data can be packed there, such as setting vertex stride to 6 bytes.</li>
</ul>

Tier 1.1 devices support the following additional formats:
<ul>
<li><b>DXGI_FORMAT_R16G16B16A16_UNORM</b>   - A16 component is ignored, other data can be packed there, such as setting vertex stride to 6 bytes</li>
<li><b>DXGI_FORMAT_R16G16_UNORM</b>   - third component assumed 0</li>
<li><b>DXGI_FORMAT_R10G10B10A2_UNORM</b>   - A2 component is ignored, stride must be 4 bytes</li>
<li><b>DXGI_FORMAT_R8G8B8A8_UNORM</b>   - A8 component is ignored, other data can be packed there, such as setting vertex stride to 3 bytes</li>
<li><b>DXGI_FORMAT_R8G8_UNORM</b>   - third component assumed 0</li>
<li><b>DXGI_FORMAT_R8G8B8A8_SNORM</b>  - A8 component is ignored, other data can be packed there, such as setting vertex stride to 3 bytes</li>
<li><b>DXGI_FORMAT_R8G8_SNORM</b>   - third component assumed 0</li>
</ul>


*IndexCount*  
Type: UINT

Number of indices in <i>IndexBuffer</i>.  Must be 0 if <i>IndexBuffer</i> is NULL.


*VertexCount*  
Type: UINT

Number of vertices in <i>VertexBuffer</i>.


*IndexBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

Array of vertex indices.  If NULL, triangles are non-indexed.  Just as with graphics, the address must be aligned to the size of <i>IndexFormat</i>.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).  Note that if an app wants to share index buffer inputs between graphics input assembler and raytracing acceleration structure build input, it can always put a resource into a combination of read states simultaneously, e.g. <b>D3D12_RESOURCE_STATE_INDEX_BUFFER</b> | <b>D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE</b>.


*VertexBuffer*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE

Array of vertices including a stride.  The alignment on the address and stride must be a multiple of the component size, so 4 bytes for formats with 32bit components and 2 bytes for formats with 16bit components.  Unlike graphics, there is no constraint on the stride, other than that the bottom 32bits of the value are all that are used - the field is UINT64 purely to make neighboring fields align cleanly/obviously everywhere.  Each vertex position is expected to be at the start address of the stride range and any excess space is ignored by acceleration structure builds.  This excess space might contain other app data such as vertex attributes, which the app is responsible for manually fetching in shaders, whether it is interleaved in vertex buffers or elsewhere.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).  Note that if an app wants to share vertex buffer inputs between graphics input assembler and raytracing acceleration structure build input, it can always put a resource into a combination of read states simultaneously, e.g. <b>D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER</b> | <b>D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE</b>

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
