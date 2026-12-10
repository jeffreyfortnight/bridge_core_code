---
author: M-Stahl
title: "ShapeXmaContext (API contents)"
description: "ShapeXMAContext APIs"
kindex: ShapeXmaContext
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeXmaContext  

ShapeXmaContext APIs
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [GetShapeXmaCurrentInputBuffer](../reference\audio\shapexmacontext\functions/getshapexmacurrentinputbuffer.md) | Gets the current input buffer. |  
| [GetShapeXmaErrorSet](../reference\audio\shapexmacontext\functions/getshapexmaerrorset.md) | Gets a flag that indicates whether an error has occurred. |  
| [GetShapeXmaErrorStatus](../reference\audio\shapexmacontext\functions/getshapexmaerrorstatus.md) | Gets the current error values. |  
| [GetShapeXmaInputBuffer0](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer0valid.md) | Gets the address of the left input buffer. |  
| [GetShapeXmaInputBuffer0Size](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer0.md) | Gets the size of the left input buffer. |  
| [GetShapeXmaInputBuffer0Valid](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer0valid.md) | Gets the validity flag of the left input buffer. |  
| [GetShapeXmaInputBuffer1](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer1valid.md) | Gets the address of the right input buffer. |  
| [GetShapeXmaInputBuffer1Size](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer1.md) | Gets the size of the right input buffer. |  
| [GetShapeXmaInputBuffer1Valid](../reference\audio\shapexmacontext\functions/getshapexmainputbuffer1valid.md) | Gets the validity flag of the right input buffer. |  
| [GetShapeXmaInputBufferReadOffset](../reference\audio\shapexmacontext\functions/getshapexmainputbufferreadoffset.md) | Gets the read offset of the current input buffer. |  
| [GetShapeXmaInputBufferValid](../reference\audio\shapexmacontext\functions/getshapexmainputbuffervalid.md) | Gets the validity flags of the input buffers. |  
| [GetShapeXmaInterruptWhenDone](../reference\audio\shapexmacontext\functions/getshapexmainterruptwhendone.md) | Reserved for internal use. |  
| [GetShapeXmaLoopEndOffset](../reference\audio\shapexmacontext\functions/getshapexmaloopendoffset.md) | Gets the end offset of the XMA context loop. |  
| [GetShapeXmaLoopStartOffset](../reference\audio\shapexmacontext\functions/getshapexmaloopstartoffset.md) | Gets the start offset of the XMA context loop. |  
| [GetShapeXmaLoopSubframeEnd](../reference\audio\shapexmacontext\functions/getshapexmaloopsubframeend.md) | Gets the number of the last subframe of the loop. |  
| [GetShapeXmaLoopSubframeSkip](../reference\audio\shapexmacontext\functions/getshapexmaloopsubframeskip.md) | Gets the number of subframes to skip at the start of the loop. |  
| [GetShapeXmaNumChannels](../reference\audio\shapexmacontext\functions/getshapexmanumchannels.md) | Gets the number of channels. |  
| [GetShapeXmaNumLoops](../reference\audio\shapexmacontext\functions/getshapexmanumloops.md) | Gets the number of XMA context loops. |  
| [GetShapeXmaNumSubframesToDecode](../reference\audio\shapexmacontext\functions/getshapexmanumsubframestodecode.md) | Gets the number of subframes to decode per pass. |  
| [GetShapeXmaNumSubframesToSkip](../reference\audio\shapexmacontext\functions/getshapexmanumsubframestoskip.md) | Gets the number of subframes to skip. |  
| [GetShapeXmaOutputBuffer](../reference\audio\shapexmacontext\functions/getshapexmaoutputbufferwriteoffset.md) | Gets the address of the output buffer. |  
| [GetShapeXmaOutputBufferNumBytesAvailable](../reference\audio\shapexmacontext\functions/getshapexmaoutputbuffernumbytesavailable.md) | Gets the number of bytes available for reading from the output buffer. |  
| [GetShapeXmaOutputBufferNumFramesAvailable](../reference\audio\shapexmacontext\functions/getshapexmaoutputbuffer.md) | Gets the number of frames available for reading from the output buffer. |  
| [GetShapeXmaOutputBufferReadOffset](../reference\audio\shapexmacontext\functions/getshapexmaoutputbuffer.md) | Gets the read offset of the output buffer. |  
| [GetShapeXmaOutputBufferSize](../reference\audio\shapexmacontext\functions/getshapexmaoutputbuffersize.md) | Gets the size of the output buffer. |  
| [GetShapeXmaOutputBufferValid](../reference\audio\shapexmacontext\functions/getshapexmaoutputbuffervalid.md) | Gets the validity flag of the output buffer. |  
| [GetShapeXmaOutputBufferWriteOffset](../reference\audio\shapexmacontext\functions/getshapexmaoutputbufferwriteoffset.md) | Gets the write offset of the output buffer. |  
| [GetShapeXmaOverlapAddBuffer](../reference\audio\shapexmacontext\functions/getshapexmaoverlapaddbuffer.md) | Gets the address of the overlap-add buffer. |  
| [GetShapeXmaPacketMetadata](../reference\audio\shapexmacontext\functions/getshapexmapacketmetadata.md) | Reserved for internal use. |  
| [GetShapeXmaParserErrorSet](../reference\audio\shapexmacontext\functions/getshapexmaparsererrorset.md) | Gets a flag that indicates whether an XMA parser error has occurred. |  
| [GetShapeXmaParserErrorStatus](../reference\audio\shapexmacontext\functions/getshapexmaparsererrorstatus.md) | Gets the current XMA parser error value. |  
| [GetShapeXmaSampleRate](../reference\audio\shapexmacontext\functions/getshapexmasamplerate.md) | Gets the sample rate. |  
| [GetShapeXmaStopWhenDone](../reference\audio\shapexmacontext\functions/getshapexmastopwhendone.md) | Reserved for internal use. |  
| [SetShapeXmaCurrentInputBuffer](../reference\audio\shapexmacontext\functions/setshapexmacurrentinputbuffer.md) | Sets the current input buffer. |  
| [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT*, const void*)](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer0size.md) | Sets the address of the left input buffer. |  
| [SetShapeXmaInputBuffer0(SHAPE_XMA_CONTEXT*, APU_ADDRESS)](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer0.md) | Sets the address of the left input buffer. |  
| [SetShapeXmaInputBuffer0Size](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer0size.md) | Sets the size of the left input buffer. |  
| [SetShapeXmaInputBuffer0Valid](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer0valid.md) | Sets the validity flag of the left input buffer. |  
| [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT*, const void*)](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer1.md) | Sets the address of the right input buffer. |  
| [SetShapeXmaInputBuffer1(SHAPE_XMA_CONTEXT*, APU_ADDRESS)](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer1.md) | Sets the address of the right input buffer. |  
| [SetShapeXmaInputBuffer1Size](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer1.md) | Sets the size of the right input buffer. |  
| [SetShapeXmaInputBuffer1Valid](../reference\audio\shapexmacontext\functions/setshapexmainputbuffer1.md) | Sets the validity flag of the right input buffer. |  
| [SetShapeXmaInputBufferReadOffset](../reference\audio\shapexmacontext\functions/setshapexmainputbufferreadoffset.md) | Sets the read offset of the current input buffer. |  
| [SetShapeXmaInputBufferValid](../reference\audio\shapexmacontext\functions/setshapexmainputbuffervalid.md) | Sets the validity flags of the input buffers. |  
| [SetShapeXmaInterruptWhenDone](../reference\audio\shapexmacontext\functions/setshapexmainterruptwhendone.md) | Reserved for internal use. |  
| [SetShapeXmaLoopEndOffset](../reference\audio\shapexmacontext\functions/setshapexmaloopendoffset.md) | Sets the end offset of the XMA context loop. |  
| [SetShapeXmaLoopStartOffset](../reference\audio\shapexmacontext\functions/setshapexmaloopstartoffset.md) | Sets the start offset of the XMA context loop. |  
| [SetShapeXmaLoopSubframeEnd](../reference\audio\shapexmacontext\functions/setshapexmaloopsubframeend.md) | Specifies the last subframe of the loop. |  
| [SetShapeXmaLoopSubframeSkip](../reference\audio\shapexmacontext\functions/setshapexmaloopsubframeskip.md) | Sets the number of subframes to skip at the start of the loop. |  
| [SetShapeXmaNumChannels](../reference\audio\shapexmacontext\functions/setshapexmanumchannels.md) | Sets the number of channels. |  
| [SetShapeXmaNumLoops](../reference\audio\shapexmacontext\functions/setshapexmanumloops.md) | Sets the number of XMA context loops. |  
| [SetShapeXmaNumSubframesToDecode](../reference\audio\shapexmacontext\functions/setshapexmanumsubframestodecode.md) | Sets the number of subframes to decode per pass. |  
| [SetShapeXmaNumSubframesToSkip](../reference\audio\shapexmacontext\functions/setshapexmanumsubframestoskip.md) | Sets the number of subframes to skip. |  
| [SetShapeXmaOutputBuffer(SHAPE_XMA_CONTEXT*, void*)](../reference\audio\shapexmacontext\functions/setshapexmaoutputbuffer_2.md) | Sets the address of the output buffer. |  
| [SetShapeXmaOutputBuffer(SHAPE_XMA_CONTEXT*, APU_ADDRESS)](../reference\audio\shapexmacontext\functions/setshapexmaoutputbuffer_2.md) | Sets the address of the output buffer. |  
| [SetShapeXmaOutputBufferReadOffset](../reference\audio\shapexmacontext\functions/setshapexmaoutputbufferreadoffset.md) | Sets the read offset of the output buffer. |  
| [SetShapeXmaOutputBufferSize](../reference\audio\shapexmacontext\functions/setshapexmaoutputbuffer.md) | Sets the size of the output buffer. |  
| [SetShapeXmaOutputBufferValid](../reference\audio\shapexmacontext\functions/setshapexmaoutputbuffervalid.md) | Sets the validity flag of the output buffer. |  
| [SetShapeXmaOverlapAddBuffer(SHAPE_XMA_CONTEXT*, void*)](../reference\audio\shapexmacontext\functions/setshapexmaoverlapaddbuffer.md) | Sets the address of the overlap-add buffer. |  
| [SetShapeXmaOverlapAddBuffer(SHAPE_XMA_CONTEXT*, APU_ADDRESS)](../reference\audio\shapexmacontext\functions/setshapexmaoverlapaddbuffer.md) | Sets the address of the overlap-add buffer. |  
| [SetShapeXmaPacketMetadata](../reference\audio\shapexmacontext\functions/setshapexmapacketmetadata.md) | Reserved for internal use. |  
| [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT*, SHAPE_XMA_SAMPLE_RATE)](../reference\audio\shapexmacontext\functions/setshapexmasamplerate_2.md) | Sets the sample rate. |  
| [SetShapeXmaSampleRate(SHAPE_XMA_CONTEXT*, UINT32)](../reference\audio\shapexmacontext\functions/setshapexmasamplerate_2.md) | Sets the sample rate. |  
| [SetShapeXmaStopWhenDone](../reference\audio\shapexmacontext\functions/setshapexmastopwhendone.md) | Reserved for internal use. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [SHAPE_XMA_CONTEXT](../reference\audio\shapexmacontext\structs/shape_xma_context.md) | The Xbox Media Audio (XMA) context. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [SHAPE_XMA_SAMPLE_RATE](../reference\audio\shapexmacontext\enums/shape_xma_sample_rate.md) | Valid sample rates. |  




