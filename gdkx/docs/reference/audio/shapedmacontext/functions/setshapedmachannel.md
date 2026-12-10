---
author: M-Stahl
title: "SetShapeDmaChannel"
description: "Sets the current channel."
kindex: SetShapeDmaChannel
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeDmaChannel  

Sets the current channel.  

## Syntax  
  
```cpp
HRESULT SetShapeDmaChannel(  
         SHAPE_DMA_CONTEXT* context,  
         UINT32 channel  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  

*channel* &nbsp;&nbsp;  
Type: UINT32  
  
The number of a channel in the audio buffer.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  

## Remarks

Channel numbers are zero-based.

The Direct Memory Access (DMA) system supports read and write functionality with automatic float-to-integer and integer-to-float conversion. The DMA system uses circular buffers containing de-interleaved samples in 128-sample blocks.

The DMA processor allows the Scalable Hardware Audio Processing Engine (SHAPE) to send data from mix buffers to main system memory and retrieve data from main system into the mix buffers for further processing. DMA is done on a block basis, transferring one audio frame of data at a time. To facilitate block-interleaved data, a skip value specifies the number of audio frame blocks in system memory to skip (from the base address) when reading or writing samples. Multichannel streams therefore require one DMA context per channel.

Audio data samples are always read and written as 32-bit values, either integer or float, as specified in the `floatConvert` flag of the [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure. Note that the direction of the DMA (read or write) is specified in the DMA command, not in the DMA context. This helps reduce the amount of data bandwidth. The DMA engine has no signal processing, but it can perform float-to-integer conversion (or integer-to-float). This allows the application CPU to process data samples in floating-point format.

To calculate the size of a DMA buffer, use the following formula:

```cpp
fullBufferSizeInBytes = 128 * 4 * numChannels * numFrames  
```

The read and write pointers are incremented as follows:

```cpp
readPointer = (readPointer + 1) % numFrames 

writePointer = (writePointer + 1) % numFrames  
```

Addresses within the audio buffer are calculated as follows:

```cpp
readAddress = audioBuffer + (128 * 4 * ((readPointer * numChannels) + channel))   

writeAddress = audioBuffer + (128 * 4 * ((writePointer * numChannels) + channel))  
```   

## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[Overview of SHAPE](../features\console\audio\overviews/shape-overview.md)  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)  
  



