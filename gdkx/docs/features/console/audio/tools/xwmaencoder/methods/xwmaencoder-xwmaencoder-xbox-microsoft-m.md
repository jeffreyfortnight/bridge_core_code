---
author: M-Stahl
title: "XWMAEncoder"
description: "Encodes an input buffer into xWMA data."
ms.assetid: M:Windows.Xbox.NativeReference.XWMAEncoder(BYTE,DWORD,WAVEFORMATEX,DWORD,BYTE,DWORD,WAVEFORMATEX,DWORD,DWORD,DWORD)
kindex: XWMAEncoder
ms.author: algren
ms.topic: reference
edited: 01/23/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XWMAEncoder
Encodes an input buffer into xWMA data. 
<a id="syntaxSection"></a>

   

## Syntax  
   
```cpp
HRESULT XWMAEncoder(
         const BYTE *pInputBuffer,
         DWORD inputBufferSize,
         const WAVEFORMATEX *pInputFormat,
         DWORD outputBitrate,
         BYTE **ppEncodedBuffer,
         DWORD *pEncodedBufferSize,
         WAVEFORMATEX **ppEncodedBufferFormat,
         DWORD *pEncodedBufferFormatSize,
         DWORD **ppDecodedPacketCumulativeBytes,
         DWORD *pDecodedPacketCumulativeBytesSize)  
```
 
<a id="ID4EG"></a>

   

### Parameters  
  
*pInputBuffer*  
Type: BYTE *

Pointer to the input buffer containing PCM data, must contain at least one frame.
  
  
*inputBufferSize*  
Type: DWORD 

Input buffer size, in bytes.
  
  
*pInputFormat*  
Type: WAVEFORMATEX *

Input buffer format.
  
  
*outputBitrate*  
Type: DWORD 

Specifies requested bit rate, must be one of 20000, 32000, 48000, 64000, 96000, 160000 or 192000. 
  
  
*ppEncodedBuffer*  
Type: BYTE **

Pointer to a pointer to the encoded data.
  
  
*pEncodedBufferSize*  
Type: DWORD *

Pointer to a DWORD containing the encoded data size, in bytes.
  
  
*ppEncodedBufferFormat*  
Type: WAVEFORMATEX **

Pointer to a pointer to the output format structure.
  
  
*pEncodedBufferFormatSize*  
Type: DWORD *

Pointer to a DWORD containing the output format structure size.
  
  
*ppDecodedPacketCumulativeBytes*  
Type: DWORD **

Decoded packet cumulative data size array (use free [] to release). Each element is the number of bytes accumulated when the corresponding WMA packet is decoded in order, must have PacketCount elements. PacketCount is set in the XAUDIO2_BUFFER_WMA structure. 
  
  
*pDecodedPacketCumulativeBytesSize*  
Type: DWORD *

Size of decoded packet cumulative data (in bytes). The number of packets = *pDecodedPacketCumulativeBytesSize / sizeof(DWORD); 

<a id="ID4EO"></a>

   

### Return value  
Type: HRESULT 

   
  
Returns S_OK if successful; otherwise, returns an error code from the following table.  
   

| Error code| Description| 
| --- | --- | 
| XWMA_E_UNSUPPORTED_FORMATTAG| Format tag must be WAVE_FORMAT_PCM or WAVE_FORMAT_IEEE_FLOAT.| 
| XWMA_E_UNSUPPORTED_FRAMERATE| nSamplesPerSec must be between 1 kHz and 200 kHz.| 
| XWMA_E_UNSUPPORTED_CHANNELS| nChannels must be 1, 2, or 6.| 
| XWMA_E_UNSUPPORTED_BITSPERSAMPLE| wBitsPerSample must be 8, 16, or 24 for integer input data or 32 for floating-point data.| 
| XWMA_E_UNSUPPORTED_BITRATE| bitrate must be 20 Kbps, 32 Kbps, 48 Kbps, 64 Kbps, 96 Kbps, 16 Kbps0, or 192 Kbps.| 

  
<a id="remarks"></a>

   

## Remarks  
   
  
The following table shows natively supported bit rates per sample rate and channel count.   
   

| Input| Output options| 
| --- | --- | --- | --- | 
| 22050 Hz mono| 20000| 
| 22050 Hz stereo| 32000| 
| 32000 Hz mono| 20000| 
| 32000 Hz stereo| 32000, 48000| 
| 44100 Hz mono| 32000, 48000| 
| 44100 Hz stereo| 32000, 48000, 96000, 192000| 
| 44100 Hz 5.1| 96000, 192000| 
| 48000 Hz stereo| 48000, 64000, 96000, 160000, 192000| 
| 48000 Hz 5.1| 48000, 192000| 

  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xwmaencoder.h  
  
**Library:** xwmaencoder.lib  
 
## See also  
[xWMA command-line encoder](../features\console\audio\tools/xwmaencode-tools.md)  


