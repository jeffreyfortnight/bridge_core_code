---
author: sdgmiller
title: "D3D12XBOX_COPY_FLAGS (Xbox One family)"
description: "Flags for controlling the copying into or filling of memory."
kindex: D3D12XBOX_COPY_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COPY_FLAGS (Xbox One family)  

Flags for controlling the copying into or filling of memory. 

## Syntax  
  
```cpp
typedef enum D3D12XBOX_COPY_FLAGS  : UINT  
{  
    D3D12XBOX_COPY_FLAG_NONE = 0x0,  
    D3D12XBOX_COPY_FLAG_RESUMMARIZE_HTILE = 0x10,  
    D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_COLOR = 0x20,  
    D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_DEPTH = 0x20,  
    D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_STENCIL = 0x40,  
    D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS = 0x60,  
    D3D12XBOX_COPY_FLAG_FORCE_PROPAGATE_COLOR_CLEAR = 0x400,  
    D3D12XBOX_COPY_FLAG_FORCE_GATHER_COLOR_FMASK = 0x800,  
    D3D12XBOX_COPY_FLAG_FORCE_ELIMINATE_DCC = 0x1000,  
    D3D12XBOX_COPY_FLAG_COPY_DEPTH_SAMPLE_TO_RED = 0x80,  
    D3D12XBOX_COPY_FLAG_COPY_STENCIL_SAMPLE_TO_RED = 0x100,  
    D3D12XBOX_COPY_FLAG_COPY_STENCIL_SAMPLE_TO_GREEN = 0x180,  
    D3D12XBOX_COPY_FLAG_COPY_DEPTH_STENCIL_SAMPLES_TO_RED_GREEN = 0x200,  
    D3D12XBOX_COPY_FLAG_INVALIDATE_HTILE = 0x400,
    D3D12XBOX_COPY_FLAG_USE_CP_DMA = 0x800
} D3D12XBOX_COPY_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_COPY_FLAG_NONE | No flags are set. |  
| D3D12XBOX_COPY_FLAG_RESUMMARIZE_HTILE | Use with depth and stencil resources to force the GPU to resummarize HTile meta-information from the base depth and stencil data of the specified resource. The resource must have been created with the D3D12XBOX_RESOURCE_FLAG_DENY_DEPTH_COMPRESSION_EXPCLEAR flag. |  
| D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_COLOR | Force the GPU to decompress a color (render target&ndash;based) resource. |  
| D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_DEPTH | Force the GPU to decompress a depth resource. |  
| D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS_EXPAND_STENCIL | Force the GPU to decompress a stencil resource. |  
| D3D12XBOX_COPY_FLAG_FORCE_DECOMPRESS | Force the GPU to decompress both depth and stencil in a resource. |
| D3D12XBOX_COPY_FLAG_FORCE_PROPAGATE_COLOR_CLEAR | Force the GPU to propagate the clear color clear. |  
| D3D12XBOX_COPY_FLAG_FORCE_GATHER_COLOR_FMASK | Force the GPU to gather the bit planes that constitute a group of fmask fragment pointers into contiguous bit values for each sampler. This enables a shader to fetch from the fmask and determine the multisample indices to use in fetching the fragment colors for compressed texture reads. |  
| D3D12XBOX_COPY_FLAG_FORCE_ELIMINATE_DCC | Force the GPU to decompress (eliminate) the DCC-compressed blocks of a DCC surface. After elimination is complete, the DCC surface contains only uncompressed blocks. This supported only on Xbox One X and Xbox Series consoles hardware. |  
| D3D12XBOX_COPY_FLAG_COPY_DEPTH_SAMPLE_TO_RED | Copy sample 0 of a depth surface to the red values of a color surface. |  
| D3D12XBOX_COPY_FLAG_COPY_STENCIL_SAMPLE_TO_RED | Copy sample 0 of a stencil surface to the red values of a color surface. |  
| D3D12XBOX_COPY_FLAG_COPY_STENCIL_SAMPLE_TO_GREEN | Copy sample 0 of a stencil surface to the green values of a color surface. |  
| D3D12XBOX_COPY_FLAG_COPY_DEPTH_STENCIL_SAMPLES_TO_RED_GREEN | Copy sample 0 of a depth surface to the red values of a color surface, and copy sample 0 of a stencil surface to the green values of the same color surface. |  
| D3D12XBOX_COPY_FLAG_INVALIDATE_HTILE | Invalidates the HTile buffer.|
| D3D12XBOX_COPY_FLAG_USE_CP_DMA | Use the Command Processor DMA engine to perform the copy instead of the GPU's Shader Engines. Use this to reduce the data dependency synchronization requirements when performing small copies. | 
  
## Remarks  
  
Use these flags to instruct the driver to copy sample 0 of a depth or stencil surface to a color surface, without performing decompression. The destination color must be decompressed. This can be used for a quick sample-0 copy of the depth and stencil into a color surface.  
  
The following methods use this enumeration:

* [CopyResourceX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copyresourcex.md)  
* [CopyMemoryToMemoryX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copymemorytomemoryx.md)  
* [FillMemoryWith32BitValueX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_fillmemorywith32bitvaluex.md)  
* [FillMemoryWith64BitValueX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_fillmemorywith64bitvaluex.md)  
* [FillMemoryWith128BitValueX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_fillmemorywith128bitvaluex.md)  
* [CopyMemoryToMemoryX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_copymemorytomemoryx.md)  
* [FillMemoryWith32BitValueX](../interfaces/id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_fillmemorywith32bitvaluex.md)  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

