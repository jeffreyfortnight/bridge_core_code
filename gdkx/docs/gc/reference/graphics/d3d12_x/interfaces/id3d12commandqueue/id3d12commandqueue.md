---
author: sdgmiller
title: "ID3D12CommandQueue (Interface contents) (Xbox One family)"
description: "Submits command lists and synchronizes their execution."
kindex: ID3D12CommandQueue
ms.author: mattbron
ms.topic: conceptual
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue (Xbox One family)  

Submits command lists and synchronizes their execution.  

## Syntax  
  
```cpp  
class ID3D12CommandQueue : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [ClearPageMappingsX](./methods/id3d12commandqueue_clearpagemappingsx.md) | Clears page mappings. |  
| [CopyPageMappingsBatchX](./methods/id3d12commandqueue_copypagemappingsbatchx.md) | Maps memory page ranges into the GPU virtual address space as one or more batches. |  
| [CopyPageMappingsX](./methods/id3d12commandqueue_copypagemappingsx.md) | Manipulates the GPU page tables on the GPU timeline. It can be called on graphics and DMA command queues, but not on compute queues. |  
| [ExecuteCommandLists](./methods/id3d12commandqueue_executecommandlists.md) | Submits an array of command lists to be executed. |  
| [ExecuteCommandLists2X](./methods/id3d12commandqueue_executecommandlists2x_x.md) | Xbox extension API for executing Command Lists. |  
| [InvalidateGraphicsTLBX](./methods/id3d12commandqueue_invalidategraphicstlbx.md) | Invalidates a graphics translation lookaside buffer. |  
| [ID3D12CommandQueue::KickoffX](./methods/id3d12commandqueue_kickoffx.md) | Submits queued graphics or compute command list segments to the GPU, for processing. |  
| [PIXGpuBeginCapture](./methods/id3d12commandqueue_pixgpubegincapture.md) | Starts the PIX GPU capture process. |  
| [PIXGpuCaptureNextFrame](./methods/id3d12commandqueue_pixgpucapturenextframe.md) | Captures the next frame of data for the GPU. |  
| [PIXGpuEndCapture](./methods/id3d12commandqueue_pixgpuendcapture.md) | Ends the PIX GPU capture process. |  
| [PresentX](./methods/id3d12commandqueue_presentx.md) | Presents a set of resources for display. |  
| [ResumeX](./methods/id3d12commandqueue_resumex.md) | Resumes from connected standby. |  
| [SetHDRToneMapperX](./methods/id3d12commandqueue_sethdrtonemapperx.md) | Sets a High Dynamic Range (HDR) tone mapper used to produce a Standard Dynamic Range (SDR) image at runtime when an HDR game enables automatic tone mapping. The SDR image is used for GameDVR, streaming, and broadcasting, but not for screenshots. Screenshots are always produced automatically by the system. |  
| [SignalX](./methods/id3d12commandqueue_signalx.md) | Updates a fence to a specified value. |  
| [SuspendX](./methods/id3d12commandqueue_suspendx.md) | Suspends for connected standby. |  

  
## Remarks  
  
On Xbox One, this interface contains (1) the [ID3D12CommandQueue](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12commandqueue) methods listed in the Direct3D 12 Reference, and (2) the Xbox One extension methods documented here.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  
  


