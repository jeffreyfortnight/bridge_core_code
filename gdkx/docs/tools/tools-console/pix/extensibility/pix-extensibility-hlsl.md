---
author: jbourdon
title: "HLSL API"
description: "Describes the PIX extensibility HLSL API."
kindex:
- extensibility
- extension
- HLSL
- PIX
ms.author: jbourdon
ms.topic: article
edited: '09/26/2023'
ms.date: '09/26/2023'
permissioned-type: private
---

# PIX Extensibility HLSL API

When developing your extensions, you can rely on :
* Having at least access to Shader Model 6.6. 
* Having access to dynamic heap indexing (`D3D12_ROOT_SIGNATURE_FLAG_CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED`). 
* Having your shaders compiled using HLSL 2021.

Aside from that, PIX will inject internal implementation code when compiling your shader to give you access to all resources and have a 
standard mean of outputting data to the viewers. The implementation is always subject to change, but the following documented API is 
guaranteed to be stable across PIX versions.

## Resource Access

The PIX HLSL API defines a set of special registers you can use to get access to resources of different pipeline stages that are 
not inherently accessible.

### Selected Resource

* `PixExt_SelectedResourceRegister`: Gives access to the resource currently selected in the pipeline view.

### Render Targets

* `PixExt_RenderTargetRegister0`: RTV0
* `PixExt_RenderTargetRegister1`: RTV1
* `PixExt_RenderTargetRegister2`: RTV2
* `PixExt_RenderTargetRegister3`: RTV3
* `PixExt_RenderTargetRegister4`: RTV4
* `PixExt_RenderTargetRegister5`: RTV5
* `PixExt_RenderTargetRegister6`: RTV6
* `PixExt_RenderTargetRegister7`: RTV7

### Depth / Stencil

* `PixExt_DepthRegister`: Depth buffer
* `PixExt_StencilRegister`: Stencil buffer

### Metadata Surfaces

* `PixExt_DccKeyRegister0`: DCC key metadata surface 0
* `PixExt_DccKeyRegister1`: DCC key metadata surface 1
* `PixExt_DccKeyRegister2`: DCC key metadata surface 2
* `PixExt_DccKeyRegister3`: DCC key metadata surface 3
* `PixExt_DccKeyRegister4`: DCC key metadata surface 4
* `PixExt_DccKeyRegister5`: DCC key metadata surface 5
* `PixExt_DccKeyRegister6`: DCC key metadata surface 6
* `PixExt_DccKeyRegister7`: DCC key metadata surface 7

* `PixExt_FMaskRegister0`: FMask metadata surface 0
* `PixExt_FMaskRegister1`: FMask metadata surface 1
* `PixExt_FMaskRegister2`: FMask metadata surface 2
* `PixExt_FMaskRegister3`: FMask metadata surface 3
* `PixExt_FMaskRegister4`: FMask metadata surface 4
* `PixExt_FMaskRegister5`: FMask metadata surface 5
* `PixExt_FMaskRegister6`: FMask metadata surface 6
* `PixExt_FMaskRegister7`: FMask metadata surface 7

* `PixExt_CMaskRegister0`: CMask metadata surface 0
* `PixExt_CMaskRegister1`: CMask metadata surface 1
* `PixExt_CMaskRegister2`: CMask metadata surface 2
* `PixExt_CMaskRegister3`: CMask metadata surface 3
* `PixExt_CMaskRegister4`: CMask metadata surface 4
* `PixExt_CMaskRegister5`: CMask metadata surface 5
* `PixExt_CMaskRegister6`: CMask metadata surface 6
* `PixExt_CMaskRegister7`: CMask metadata surface 7

* `PixExt_HTileRegister`: HTile metadata surface

### Input Assembly Stage Resources

* `PixExt_IndexBufferRegister`: Index buffer

* `PixExt_VertexBufferRegister0`: Vertex buffer 0
* `PixExt_VertexBufferRegister1`: Vertex buffer 1
* `PixExt_VertexBufferRegister2`: Vertex buffer 2
* `PixExt_VertexBufferRegister3`: Vertex buffer 3
* `PixExt_VertexBufferRegister4`: Vertex buffer 4
* `PixExt_VertexBufferRegister5`: Vertex buffer 5
* `PixExt_VertexBufferRegister6`: Vertex buffer 6
* `PixExt_VertexBufferRegister7`: Vertex buffer 7
* `PixExt_VertexBufferRegister8`: Vertex buffer 8
* `PixExt_VertexBufferRegister9`: Vertex buffer 9
* `PixExt_VertexBufferRegister10`: Vertex buffer 10
* `PixExt_VertexBufferRegister11`: Vertex buffer 11
* `PixExt_VertexBufferRegister12`: Vertex buffer 12
* `PixExt_VertexBufferRegister13`: Vertex buffer 13
* `PixExt_VertexBufferRegister14`: Vertex buffer 14
* `PixExt_VertexBufferRegister15`: Vertex buffer 15
* `PixExt_VertexBufferRegister16`: Vertex buffer 16
* `PixExt_VertexBufferRegister17`: Vertex buffer 17
* `PixExt_VertexBufferRegister18`: Vertex buffer 18
* `PixExt_VertexBufferRegister19`: Vertex buffer 19
* `PixExt_VertexBufferRegister20`: Vertex buffer 20
* `PixExt_VertexBufferRegister21`: Vertex buffer 21
* `PixExt_VertexBufferRegister22`: Vertex buffer 22
* `PixExt_VertexBufferRegister23`: Vertex buffer 23
* `PixExt_VertexBufferRegister24`: Vertex buffer 24
* `PixExt_VertexBufferRegister25`: Vertex buffer 25
* `PixExt_VertexBufferRegister26`: Vertex buffer 26
* `PixExt_VertexBufferRegister27`: Vertex buffer 27
* `PixExt_VertexBufferRegister28`: Vertex buffer 28
* `PixExt_VertexBufferRegister29`: Vertex buffer 29
* `PixExt_VertexBufferRegister30`: Vertex buffer 30
* `PixExt_VertexBufferRegister31`: Vertex buffer 31

### Execute Indirect

* `PixExt_IndirectArgs`: Indirect arguments buffer

## Shader Input

You can use the `PixExt_ComputeInput` structure as an input to your main shader function. This is a helper and not mandatory to use.

```
struct PixExt_ComputeInput
{
    uint3 dispatchThreadId : SV_DispatchThreadID;
    uint3 groupId : SV_GroupID;
    uint3 groupThreadId : SV_GroupThreadID;
    uint groupIndex : SV_GroupIndex;
};
```

You get access to the selected input information through these functions.

```
// Currently selected sample
uint PixExt_GetSelectedSample();

// Currently selected mip
uint PixExt_GetSelectedMip();

// Currently selected slice
uint PixExt_GetSelectedSlice();
```

Selected event arguments are available through these functions.

```hlsl
// For a DrawIndexedInstanced event,
// returns the IndexCountPerInstance.
uint PixExt_GetIndexCountPerInstance();

// For a DrawIndexedInstanced event,
// returns the StartIndexLocation
uint PixExt_GetStartIndexLocation();

// For a DrawInstanced event,
// returns the VertexCountPerInstance.
uint PixExt_GetVertexCountPerInstance();

// For a DrawInstanced event,
// returns the StartVertexLocation.
uint PixExt_GetStartVertexLocation();

// For a DrawInstanced or DrawIndexedInstanced event,
// returns the InstanceCount.
uint PixExt_GetInstanceCount();

// For a DrawInstanced or DrawIndexedInstanced event,
// returns the StartInstanceLocation.
uint PixExt_GetStartInstanceLocation();

// For a Dispatch or DispatchMesh event,
// returns the ThreadGroupCountX.
uint PixExt_GetThreadGroupCountX();

// For a Dispatch or DispatchMesh event,
// returns the ThreadGroupCountY.
uint PixExt_GetThreadGroupCountY();

// For a Dispatch or DispatchMesh event,
// returns the ThreadGroupCountZ.
uint PixExt_GetThreadGroupCountZ();
```

## Shader Output

You output data to the viewers using the following functions.

```
// Stores the given index for mesh viewer display.
//
// offset: Offset into the index buffer to write to.
// index: Index to write.
void PixExt_StoreIndex(uint offset, uint index)

// Stores the given vertex position for mesh viewer display.
//
// offset: Offset into the vertex buffer to write to.
// vertex: Vertex position to write.
void PixExt_StoreVertex(uint offset, float4 vertex)

// Stores the given INT pixel data for texture viewer display.
//
// offset: Pixel position to write to.
// pixel: Pixel data to write.
void PixExt_StorePixel_Int(uint2 offset, int4 pixel)

// Stores the given UINT pixel data for texture viewer display.
//
// offset: Pixel position to write to.
// pixel: Pixel data to write.
void PixExt_StorePixel_Uint(uint2 offset, uint4 pixel)

// Stores the given FLOAT pixel data for texture viewer display.
//
// offset: Pixel position to write to.
// pixel: Pixel data to write.
void PixExt_StorePixel_Float(uint2 offset, float4 pixel)
```

## See also

[PIX](../gpu/pix-gpu-resources.md)

[Extensibility](../tools\tools-console\pix/pix.md)

[Settings](../tools\tools-console\pix/pix.md)

[Texture Viewer Extensibility](../tools\tools-console\pix/pix.md)

[Mesh Viewer Extensibility](../tools\tools-console\pix/pix.md)


