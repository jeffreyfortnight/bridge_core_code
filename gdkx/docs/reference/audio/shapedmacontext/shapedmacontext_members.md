---
author: M-Stahl
title: "ShapeDmaContext (API contents)"
description: "ShapeDmaContext"
kindex: ShapeDmaContext
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeDmaContext  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [GetShapeDmaAudioBuffer](../reference\audio\shapedmacontext\functions/getshapedmaaudiobuffer.md) | Gets the DMA audio buffer. |  
| [GetShapeDmaBufferFull](../reference\audio\shapedmacontext\functions/getshapedmabufferfull.md) | Gets the buffer-full flag. |  
| [GetShapeDmaBytesPerFrame](../reference\audio\shapedmacontext\functions/getshapedmabytesperframe.md) | Gets the number of bytes per frame. |  
| [GetShapeDmaChannel](../reference\audio\shapedmacontext\functions/getshapedmachannel.md) | Gets the current audio channel. |  
| [GetShapeDmaFloatSamples](../reference\audio\shapedmacontext\functions/getshapedmafloatsamples.md) | Gets the flag that indicates whether samples are floating point or 32-bit integer. |  
| [GetShapeDmaFramesAvailable](../reference\audio\shapedmacontext\functions/getshapedmaframesavailable.md) | Gets the number of frames available to read. |  
| [GetShapeDmaFramesFree](../reference\audio\shapedmacontext\functions/getshapedmaframesfree.md) | Gets the number of frames available to write to. |  
| [GetShapeDmaMixBufferPeakMagnitude](../reference\audio\shapedmacontext\functions/getshapedmamixbufferpeakmagnitude.md) | Gets the peak magnitude of the DMA mix buffer. |  
| [GetShapeDmaNumBytes](../reference\audio\shapedmacontext\functions/getshapedmanumbytes.md) | Gets the number of bytes in the audio buffer. |  
| [GetShapeDmaNumChannels](../reference\audio\shapedmacontext\functions/getshapedmanumchannels.md) | Gets the number of channels in the DMA audio buffer. |  
| [GetShapeDmaNumFrames](../reference\audio\shapedmacontext\functions/getshapedmanumframes.md) | Gets the number of DMA frames. |  
| [GetShapeDmaPeakMagnitude](../reference\audio\shapedmacontext\functions/getshapedmapeakmagnitude.md) | Gets the peak magnitude. |  
| [GetShapeDmaReadPointer](../reference\audio\shapedmacontext\functions/getshapedmareadpointer.md) | Gets the DMA read pointer. |  
| [GetShapeDmaReadWriteFull](../reference\audio\shapedmacontext\functions/getshapedmareadwritefull.md) | Gets a 32-bit value that contains the read and write pointers and the buffer-full flag. |  
| [GetShapeDmaTimestamp](../reference\audio\shapedmacontext\functions/getshapedmatimestamp.md) | Gets the DMA time stamp. |  
| [GetShapeDmaWritePointer](../reference\audio\shapedmacontext\functions/getshapedmawritepointer.md) | Gets the DMA write pointer. |  
| [IncrementShapeDmaReadPointer](./functions/incrementshapedmareadpointer.md) | Increments the read pointer. |  
| [IncrementShapeDmaWritePointer](./functions/incrementshapedmawritepointer.md) | Increments the write pointer. |  
| [SetShapeDmaAudioBuffer function](../features\console\audio\overviews/audio.md) | Sets the DMA audio buffer. |  
| [SetShapeDmaAudioBuffer](../features\console\audio\overviews/audio.md) | Sets the DMA audio buffer. |  
| [SetShapeDmaBufferFull](../reference\audio\shapedmacontext\functions/setshapedmabufferfull.md) | Sets the buffer-full flag. |  
| [SetShapeDmaChannel](../reference\audio\shapedmacontext\functions/setshapedmachannel.md) | Sets the current channel. |  
| [SetShapeDmaFloatSamples](../reference\audio\shapedmacontext\functions/setshapedmafloatsamples.md) | Sets the flag that indicates whether samples are floating point or 32-bit integer. |  
| [SetShapeDmaNumChannels](../reference\audio\shapedmacontext\functions/setshapedmanumchannels.md) | Sets the number of channels in the DMA audio buffer. |  
| [SetShapeDmaNumFrames](../reference\audio\shapedmacontext\functions/setshapedmanumframes.md) | Sets the number of DMA frames. |  
| [SetShapeDmaReadPointer](../reference\audio\shapedmacontext\functions/setshapedmareadpointer.md) | Sets the DMA read pointer. |  
| [SetShapeDmaReadWriteFull](../reference\audio\shapedmacontext\functions/setshapedmareadwritefull.md) | Sets the read and write pointers and buffer-full flag in a single atomic operation. |  
| [SetShapeDmaWritePointer](../reference\audio\shapedmacontext\functions/setshapedmawritepointer.md) | Sets the DMA write pointer. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [SHAPE_DMA_CONTEXT](../reference\audio\shapedmacontext\structs/shape_dma_context.md) | The DMA context structure. |  
| [SHAPE_DMA_READ_WRITE_FULL](../reference\audio\shapedmacontext\structs/shape_dma_read_write_full.md) | Structure used to query read and write pointers and buffer-full flag in one operation. |  

  




