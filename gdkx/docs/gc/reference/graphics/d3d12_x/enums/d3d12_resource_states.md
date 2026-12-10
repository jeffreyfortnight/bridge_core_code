---
author: sdgmiller
title: "D3D12_RESOURCE_STATES (Xbox One family)"
description: "Specifies the state of a resource in relation to how the resource is being used."
kindex: D3D12_RESOURCE_STATES
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_RESOURCE_STATES (Xbox One family)  

Specifies the state of a resource in relation to how the resource is being used.  

## Syntax  
  
```cpp
typedef enum D3D12_RESOURCE_STATES
{  
    D3D12_RESOURCE_STATE_COMMON = 0,  
    D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER = 0x0001,  
    D3D12_RESOURCE_STATE_INDEX_BUFFER = 0x0002,  
    D3D12_RESOURCE_STATE_RENDER_TARGET = 0x0004,  
    D3D12_RESOURCE_STATE_UNORDERED_ACCESS = 0x0008,  
    D3D12_RESOURCE_STATE_DEPTH_WRITE = 0x0010,  
    D3D12_RESOURCE_STATE_DEPTH_READ = 0x0020,  
    D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE = 0x0040,  
    D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE = 0x0080,  
    D3D12_RESOURCE_STATE_STREAM_OUT = 0x0100,  
    D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT = 0x0200,  
    D3D12_RESOURCE_STATE_COPY_DEST = 0x0400,  
    D3D12_RESOURCE_STATE_COPY_SOURCE = 0x0800,  
    D3D12_RESOURCE_STATE_RESOLVE_DEST = 0x1000,  
    D3D12_RESOURCE_STATE_RESOLVE_SOURCE = 0x2000,  
    D3D12_RESOURCE_STATE_GENERIC_READ = D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER | D3D12_RESOURCE_STATE_INDEX_BUFFER | D3D12_RESOURCE_STATE_COPY_SOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,  
    D3D12_RESOURCE_STATE_PRESENT = 0,  
    D3D12_RESOURCE_STATE_PREDICATION = D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_COLOR = 0x00400000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH = 0x00400000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_STENCIL = 0x00800000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH_STENCIL = D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH | D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_STENCIL,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_INDIRECT_COLOR_CLEAR = 0x01000000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_SCATTERED_COLOR_FMASK = 0x02000000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_COLOR = 0x04000000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH = 0x04000000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_STENCIL = 0x08000000,  
    D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH_STENCIL = D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH | D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_STENCIL,  
} D3D12_RESOURCE_STATES  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_STATE_COMMON | Applications should transition to this state only when accessing a resource across different types of graphics engines. Specifically, a resource must be in this state before it is used on a COPY queue (if it was previously used on a DIRECT or COMPUTE queue) or on a DIRECT or COMPUTE queue (if it was previously used on a COPY queue). This restriction does not exist when data is being accessed between DIRECT and COMPUTE queues.<br/><br/>The COMMON state can be used on a COPY queue wherever the implicit state transitions are used. For more information, see the [Multi-queue resource access](https://learn.microsoft.com/windows/win32/direct3d12/user-mode-heap-synchronization#multi-queue-resource-access) section in [Synchronization and Multi-Engine](https://learn.microsoft.com/windows/desktop/direct3d12/user-mode-heap-synchronization#multi-queue-resource-access). In addition, for CPU access to be valid, textures must be in the COMMON state, assuming they were created in a CPU-visible heap in the first place. |  
| D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER | A subresource must be in this state when it's accessed by the 3D pipeline as a vertex buffer or constant buffer. This is a read-only state.|  
| D3D12_RESOURCE_STATE_INDEX_BUFFER | A subresource must be in this state when it's accessed by the 3D pipeline as an index buffer. This is a read-only state.|  
| D3D12_RESOURCE_STATE_RENDER_TARGET | The resource is used as a render target. A subresource must be in this state when it's rendered to or when it's cleared with [ClearRenderTargetView](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-clearrendertargetview). This is a write-only state. To read from a render target as a shader resource, the resource must be in either D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE or D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE.|  
| D3D12_RESOURCE_STATE_UNORDERED_ACCESS | The resource is used for unordered access. A subresource must be in this state when it's accessed by the 3D pipeline via an unordered access view. A subresource must also be in this state when it's cleared by calling [ClearUnorderedAccessViewInt](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-clearunorderedaccessviewuint) or [ClearUnorderedAccessViewFloat](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-clearunorderedaccessviewfloat). This is a read/write state.|  
| D3D12_RESOURCE_STATE_DEPTH_WRITE | DEPTH_WRITE state is mutually exclusive with other states. Use it for [ClearDepthStencilView](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist-cleardepthstencilview) when the flags (see D3D12_CLEAR_FLAGS) indicate that a specified subresource is to be cleared or when it's to be used in a writable depth stencil view (see D3D12_DSV_FLAGS when the PSO has depth-write enabled (see D3D12_DEPTH_STENCIL_DESC).|  
| D3D12_RESOURCE_STATE_DEPTH_READ | DEPTH_READ is a state that can be combined with other states. Use it when the subresource is in a read-only depth stencil view or when the DepthEnable parameter of D3D12_DEPTH_STENCIL_DESC is false. It can be combined with other read states&mdash;such as D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, to allow the use of the resource for the depth or stencil test&mdash;and accessed by a shader within the same draw call. Using it when depth will be written by a draw call or a clear command is invalid.|  
| D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | The resource is used with a shader other than the pixel shader. A subresource must be in this state before being read by any stage (other than the pixel shader stage) via a shader resource view. You can still use the resource in a pixel shader with this flag, as long as it also has the flag D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE set. This is a read-only state.|  
| D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | The resource is used with a pixel shader. A subresource must be in this state before being read by the pixel shader via a shader resource view. This is a read-only state.|  
| D3D12_RESOURCE_STATE_STREAM_OUT | The resource is used with stream output. A subresource must be in this state when it's accessed by the 3D pipeline as a stream-out target. This is a write-only state.|  
| D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT | The resource is used as an indirect argument. Subresources must be in this state when they are used as the argument buffer passed to the indirect drawing method ID3D12GraphicsCommandList::ExecuteIndirect. This is a read-only state.|  
| D3D12_RESOURCE_STATE_COPY_DEST | The resource is used as the destination in a copy operation. Subresources must be in this state when they are used as the destination of a copy or blt operation. This is a write-only state.|  
| D3D12_RESOURCE_STATE_COPY_SOURCE | The resource is used as the source in a copy operation. Subresources must be in this state when they are used as the source of a copy or blt operation. This is a read-only state.|  
| D3D12_RESOURCE_STATE_RESOLVE_DEST | The resource is used as the destination in a resolve operation.|  
| D3D12_RESOURCE_STATE_RESOLVE_SOURCE | The resource is used as the source in a resolve operation.|  
| D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE | |  
| D3D12_RESOURCE_STATE_GENERIC_READ | This is the required starting state for upload heaps. Applications should avoid this state when possible and, instead, transition resources only to the states that are actually used.|  
| D3D12_RESOURCE_STATE_PRESENT | Synonymous with D3D12_RESOURCE_STATE_COMMON.|  
| D3D12_RESOURCE_STATE_PREDICATION | Used for Predication.|  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_COLOR | Preserves compressed color data. Here are a few examples of how this value can be used: {::nomarkdown}<ul><li>You want to skip DCC when a texture is not only DCC-compressed but also "texture compatible".</li><li>An MSAA texture is fmask-compressed, and you want to resolve it manually.</li></ul> |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH | Preserves compressed depth data. One example of this value's use involves skipping the depth decompression when a texture is depth compressed as well as "texture compatible". |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_STENCIL | Preserves compressed stencil data. One example of this value's use involves skipping the decompression of stencil data when only the decompression of depth data is required; at some point, the driver might do this automatically. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_DEPTH_STENCIL | Preserves compressed depth stencil data. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_INDIRECT_COLOR_CLEAR | Preserves the indirect clear color data. Here's one example of how this value might be used: A texture is cmask **fast cleared**, and you want to skip the **fast clear eliminate** and instead check cmask manually. See [Cmask decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/overviews/cmask-decoding) for more details.|
| D3D12XBOX_RESOURCE_STATE_PRESERVE_SCATTERED_COLOR_FMASK | Preserves scattered-color fmask data. Here's one example of how this value might be used: An MSAA texture uses a compressed fmask, and the fmask was created as **texture compatible**, to skip the fmask decompression. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_COLOR | Preserves expanded color data. When transitioning to a render target, do not re-enable compression. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH | Preserves expanded depth data. When transitioning to a depth buffer, do not re-enable compression. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_STENCIL | Preserves expanded stencil data. When transitioning to a stencil buffer, do not re-enable compression. |  
| D3D12XBOX_RESOURCE_STATE_PRESERVE_EXPANDED_DEPTH_STENCIL | Preserves expanded depth and stencil data. |  
  
## Remarks

The following functions use this enumeration: 

* [CreateCommittedResource](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcommittedresource)
* [CreatePlacedResource](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createplacedresource)
* [CreateReservedResource](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createreservedresource)

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with D3D12XBOX_RESOURCE_STATE_PRESERVE_COMPRESSED_COLOR. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_RESOURCE_STATES](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_resource_states).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
[Cmask deocoding](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/overviews/cmask-decoding)

