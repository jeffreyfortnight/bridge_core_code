---
author: M-Stahl
title: "XAudio2XMAEncoder"
description: "Encodes the input streams into XMA format."
ms.assetid: M:Windows.Xbox.NativeReference.XAudio2XMAEncoder(DWORD,XMAENCODERSTREAM,DWORD,DWORD,DWORD,VOID,DWORD,XMA2WAVEFORMATEX,DWORD,DWORD,DWORD)
kindex: XAudio2XMAEncoder
ms.author: algren
ms.topic: reference
edited: 01/17/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XAudio2XMAEncoder
Encodes the input streams into XMA format. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT XAudio2XMAEncoder(
         DWORD InputStreamCount,
         const XMAENCODERSTREAM *pStreams,
         DWORD Compression,
         DWORD Flags,
         DWORD BlockSizeInKbytes,
         VOID **ppEncodedBuffer,
         DWORD *pEncodedBufferSize,
         XMA2WAVEFORMATEX **ppEncodedBufferFormat,
         DWORD *pEncodedBufferFormatSize,
         DWORD **ppSeekTable,
         DWORD *pSeekTableSize)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*InputStreamCount*  
Type: DWORD 

Number of input streams.
  
  
*pStreams*  
Type: XMAENCODERSTREAM *

Pointer to the input streams.
  
  
*Compression*  
Type: DWORD 

XMA2 compression quality level to use (1 to 100).
  
  
*Flags*  
Type: DWORD 

Zero, or one or more of the following flags.   

| Flag | Value | Description |  
| --- | --- | --- |  
| XMAENCODER_LOOP | 0x00000001 | Use loop points if present, resampling the wave to make the loop points align to 128 sample boundaries.&nbsp;If loop points aren't present, loop the wave from start to finish and resample the wave so that the loop end [full length] of the wave aligns to a 128 sample boundary. |  
| XMAENCODER_NOFILTER | 0x00000002 | Set no filtering. |  
| XMAENCODER_DECODEFROMXMA | 0x00000004 | Not supported for in-memory encoder. |  
| XMAENCODER_VERBOSE | 0x00000008 | Enable debug output. |  
| XMAENCODER_PACKSTREAMS | 0x00000010 | Pack channels into the fewest streams possible. |  

 
  
  
*BlockSizeInKbytes*  
Type: DWORD 

XMA2 compression block size to use in KB (2 to 8190). This can't be zero.
  
  
*ppEncodedBuffer*  
Type: VOID **

Pointer to a pointer to the buffer to contain the encoded data.
  
  
*pEncodedBufferSize*  
Type: DWORD *

Pointer to a DWORD to contain the encoded buffer size.
  
  
*ppEncodedBufferFormat*  
Type: XMA2WAVEFORMATEX **

Pointer to a pointer to a structure to contain the format details of the encoded streams.
  
  
*pEncodedBufferFormatSize*  
Type: DWORD *

Pointer to a DWORD to contain the size of the format structure.
  
  
*ppSeekTable*  
Type: DWORD **

Pointer to a pointer to contain the seek table.
  
  
*pSeekTableSize*  
Type: DWORD *

Pointer to a DWORD to contain the seek table size.

<a id="ID4EO"></a>

   

### Return value  
Type: HRESULT 

   
  
Returns S_OK if successful; otherwise, returns an error code from the following table.  
   

| Error code| Implementation| Description|  
| --- | --- | --- |  
| XMAENCODER_E_OUTOFMEMORY | E_OUTOFMEMORY| Out of memory. |  
| XMAENCODER_E_INVALIDARG | E_INVALIDARG| Invalid arg. |  
| XMAENCODER_E_NOTIMPL | E_NOTIMPL| Not implemented. |  
| XMAENCODER_E_FAIL | E_FAIL| Unknown error. |  
| XMAENCODER_E_INVALIDLOOP | XMAENCODERERROR(0x001) | The loop points are invalid. |  
| XMAENCODER_E_UNSUPPORTEDFORMAT | XMAENCODERERROR(0x002) | Format is invalid. |  
| XMAENCODER_E_OUTOFRANGE | XMAENCODERERROR(0x003) | Parameter is out of valid range. |  
| XMAENCODER_E_READFAILED | XMAENCODERERROR(0x004) | Read operation failed. |  
| XMAENCODER_E_INVALIDFRAME | XMAENCODERERROR(0x005) | Invalid XMA frame. |  
| XMAENCODER_E_INCOMPLETEFRAME | XMAENCODERERROR(0x006) | Incomplete XMA frame. |  
| XMAENCODER_E_ZEROSTUFFINGBIT | XMAENCODERERROR(0x007) | Stuffing bit is zero. |  
| XMAENCODER_E_GETDATAFAILED | XMAENCODERERROR(0x008) | Data fetch failed. |  

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xmaencoder.h  
  
**Library:** xmaencoder.lib  
 
## See also  
[XMA2 encoder tool](../features\console\audio\tools/xma2encodertool.md)  


