---
author: sdgmiller
title: "ID3D12XboxDmaCommandList (Interface contents) (Xbox One family)"
description: "A dedicated interface for D3D12_COMMAND_LIST_TYPE_COPY."
kindex: ID3D12XboxDmaCommandList
ms.author: mattbron
ms.topic: conceptual
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList (Xbox One family)  

A dedicated interface for **D3D12_COMMAND_LIST_TYPE_COPY** on Xbox One.  

## Syntax  
  
```cpp  
class ID3D12XboxDmaCommandList : public ID3D12CommandList  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ID3D12XboxDmaCommandList::BeginEvent](./methods/id3d12xboxdmacommandlist_beginevent.md) | For internal use only. |  
| [BeginQuery](./methods/id3d12xboxdmacommandlist_beginquery.md) | Starts a query running. |  
| [ID3D12XboxDmaCommandList::Close](./methods/id3d12xboxdmacommandlist_close.md) | Gracefully cleans up the running streams. |  
| [CopyBufferRegion](./methods/id3d12xboxdmacommandlist_copybufferregion.md) | Copies a region of a buffer from one resource to another. |  
| [CopyLastErrorCodeToMemoryX](./methods/id3d12xboxdmacommandlist_copylasterrorcodetomemoryx.md) | Copies the last error code to memory. |  
| [ID3D12XboxDmaCommandList::CopyMemoryToMemoryX](./methods/id3d12xboxdmacommandlist_copymemorytomemoryx.md) | Copies data from one GPU virtual address to another. |  
| [CopyResource](./methods/id3d12xboxdmacommandlist_copyresource.md) | Copies a resource. |  
| [CopyTextureRegion](./methods/id3d12xboxdmacommandlist_copytextureregion.md) | Copies a region of a source texture to a specified location in a destination texture. |  
| [CopyTiles](./methods/id3d12xboxdmacommandlist_copytiles.md) | Copies tiles from a buffer to a tiled resource, or vice versa. |  
| [ID3D12XboxDmaCommandList::EndEvent](./methods/id3d12xboxdmacommandlist_endevent.md) | For internal use only. |  
| [EndQuery](./methods/id3d12xboxdmacommandlist_endquery.md) | Ends a running query. |  
| [EnqueueDwordsX](./methods/id3d12xboxdmacommandlist_enqueuedwordsx.md) | Copies an array of SDMA command packet DWORD values into the command list. This method is for developer experimentation and is not functional on retail builds of Direct3D 12. |  
| [ID3D12XboxDmaCommandList::FillMemoryWith32BitValueX](./methods/id3d12xboxdmacommandlist_fillmemorywith32bitvaluex.md) | Fills the specified range of GPU memory (a memory buffer) with the specified 32-bit value. |  
| [JPEGDecodeMemoryX](./methods/id3d12xboxdmacommandlist_jpegdecodememoryx.md) | Decodes a JPEG resource. |  
| [ID3D12XboxDmaCommandList::KickoffX](./methods/id3d12xboxdmacommandlist_kickoffx.md) | Submits queued DMA command list segments to the GPU, for processing. |  
| [LZCompressMemoryX](./methods/id3d12xboxdmacommandlist_lzcompressmemoryx.md) | Compresses memory to the LZ format. |  
| [LZDecompressMemoryX](./methods/id3d12xboxdmacommandlist_lzdecompressmemoryx.md) | Decompresses memory from the LZ format. |  
| [ID3D12XboxDmaCommandList::Reset](./methods/id3d12xboxdmacommandlist_reset.md) | Resets the DMA command list by using the specified allocator and, optionally, the specified initial state of the pipeline. |  
| [ResolveQueryData](./methods/id3d12xboxdmacommandlist_resolvequerydata.md) | Extracts data from a query. Works with all heap types: default, upload, and readback. |  
| [ResourceBarrier](./methods/id3d12xboxdmacommandlist_resourcebarrier.md) | Notifies the driver that it needs to synchronize multiple accesses to resources, for example, by synchronizing reading and writing to the same texture. |  
| [ID3D12XboxDmaCommandList::SetMarker](./methods/id3d12xboxdmacommandlist_setmarker.md) | For internal use only. |  
| [ID3D12XboxDmaCommandList::Wait64BitValueX](./methods/id3d12xboxdmacommandlist_wait64bitvaluex.md) | Waits on the 64-bit value at a specified source location in memory, to satisfy a comparison condition. |  
| [ID3D12XboxDmaCommandList::Write64BitValueBottomOfPipeX](./methods/id3d12xboxdmacommandlist_write64bitvaluebottomofpipex.md) | Writes a 64-bit value at the bottom of the pipeline to a specified destination in memory. |  
  
  
## Remarks  
  
Xbox One does not support the usage of [D3D12_COMMAND_LIST_TYPE_COPY](../../enums/d3d12_command_list_type.md) with the standard [ID3D12GraphicsCommandList](../id3d12graphicscommandlist/id3d12graphicscommandlist.md) interface. Instead, Xbox One provides a dedicated interface for copying: **ID3D12XboxDmaCommandList**.  

If you plan to write cross-platform code for Direct3D 12 copy command lists, use a typedef to define the appropriate copy command.

The Xbox Series X&#124;S family of devices does not support DMA engine codec extensions, in favor of the much more capable MDU hardware exposed via DirectStorage. The following ID3D12XboxDmaCommandList APIs have been removed from d3d12_xs.h:

* CopyLastErrorCodeToMemoryX
* JPEGDecodeMemoryX
* LZCompressMemoryX
* LZDecompressMemoryX
  
## Requirements  
  
**Header:** d3d12_x.h, d3d12_xs.h
  
**Supported platforms:** Xbox One family  Xbox Series X&#124;S
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


