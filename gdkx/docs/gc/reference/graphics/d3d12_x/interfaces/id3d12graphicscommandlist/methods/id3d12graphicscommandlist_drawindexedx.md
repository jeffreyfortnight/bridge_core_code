---
author: sdgmiller
title: "DrawIndexedX (Xbox One family)"
description: "Draws indexed primitives as a more efficient alternative to DrawIndexedInstanced."
kindex:
- ID3D12GraphicsCommandList::DrawIndexedX
- DrawIndexedX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DrawIndexedX (Xbox One family)  

Draws indexed primitives. This method provide a more efficient alternative to standard Direct3D 12 method [DrawIndexedInstanced](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-drawindexedinstanced).

## Syntax  
  
```cpp
void DrawIndexedX(  
         D3D12_GPU_VIRTUAL_ADDRESS IndexBufferLocation,  
         DXGI_FORMAT IndexFormat,  
         UINT IndexCount,  
         UINT IndexOffset  
)  
```  
  
### Parameters  
  
*IndexBufferLocation* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The GPU virtual address of the index buffer to be used for this draw.  

*IndexFormat* &nbsp;&nbsp;\_In\_  
Type: [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)  
  
A **DXGI_FORMAT** value for the index-buffer format. Can be **DXGI_FORMAT_R16_UINT** or **DXGI_FORMAT_R32_UINT**.  

*IndexCount* &nbsp;&nbsp;\_In\_  
Type: UINT  

The number of indices to read from the index buffer.  

*IndexOffset* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
A 32-bit offset added to every index as it is read from the index buffer. Its usage is similar to that of the *BaseVertexLocation* parameter that is passed in  **DrawIndexedInstanced**, except that it also offsets the value returned by SV_VertexID. This latter property can be useful as a draw identifier when an input layout is not used for the vertex shader.  
  
### Return value

Type: void
  
## Remarks  
  
By packing shader waves of consecutive **DrawIndexedX** calls, this API can achieve performance that's better than that of **DrawIndexedInstanced**. Wave packing happens automatically, when no other state changes are made in between **DrawIndexedX** invocations; if state changes are made in between, then the draws execute as they normally do in isolation, without wave packing. To benefit from wave packing, only the index buffer and index format can change from call to call.  

The expected usage is to define some number of bits of SV_VertexID as a draw identifier and use *IndexOffset* to specify that identifier to the shader. This usage implies that input layouts cannot be used and that you will have to manually fetch the vertices. You can use vertex shader intrinsics for unpacking upon the loading of vertex formats this purpose.  

Typically, depth-only rendering is the most straightforward scenario to adapt to the wave packing property of **DrawIndexedX**. Vertex data must be accessible to all draws, as with a single big buffer spanning all vertex data, and per-draw arguments should be in global arrays. Color rendering can also benefit, but this most likely requires dynamic indexing of textures or using texture atlases to avoid state changes between DrawIndexedX calls.  

**DrawIndexedX** leaves the current index buffer in an undefined state, so [IASetIndexBuffer](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-iasetindexbuffer) must be called before any subsequent **DrawIndexedInstanced** calls.  

This API enables the application to decide how many bits to use for indexing vertices and how many bits to use for the instance index. For example, you could do instancing with 16-bit indices by issuing a series of draw calls that add 65536 to IndexOffset each time, then doing the following in the shader:  

```
      instanceId = SV_VertexID >> 16;
      realVertexId = SV_VertexID & 0xffff;  
```

The application determines how many bits to reserve for instances and how many vertices to pack into a vertex buffer. This creates a tradeoff; you can pack more meshes in, but then you'd get a smaller maximum instance count. If you do go for more vertices, however, two things happen: you might need 32-bit indices, and you might have to loop N times, because you'd overflow the maximum number of instances. Looping should not be a big issue, because you'll still have the majority of the benefits from wave packing.  

Another scenario is that you could pack even more information into IndexOffset, passing per-instance data to the shader, for example:  

```
      vertexShaderFog = SV_VertexId & 0x80000000;
      instanceId = (SV_VertexID & 0x7fffffff) >> 16;
      realVertexId = SV_VertexID & 0xffff;  
```
  
## Requirements  
  
**Header:** d3d12_x.h
  
***Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family, Xbox Series consoles  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[DrawIndexedInstanced](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-drawindexedinstanced)

