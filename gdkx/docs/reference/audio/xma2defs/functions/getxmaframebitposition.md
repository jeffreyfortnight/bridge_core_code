---
author: M-Stahl
title: "GetXmaFrameBitPosition"
description: "Calculates the bit offset of a specified frame within an XMA block or a set of blocks."
kindex: GetXmaFrameBitPosition
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaFrameBitPosition  

Calculates the bit offset of a specified frame within an Xbox Media Audio (XMA) block or within a set of blocks.  

## Syntax  
  
```cpp
DWORD GetXmaFrameBitPosition(  
         const BYTE* pXmaData,  
         DWORD nXmaDataBytes,  
         DWORD nStreamIndex,  
         DWORD nDesiredFrame  
)  
```  
  
### Parameters  
  
*pXmaData* &nbsp;&nbsp;\_In\_bytecount\_(nXmaDataBytes)  
Type: BYTE*  


Pointer to XMA blocks.  


*nXmaDataBytes* &nbsp;&nbsp;  
Type: DWORD  

Size of pXmaData, in bytes.  

*nStreamIndex* &nbsp;&nbsp;  
Type: DWORD  

  
Stream within which to seek.  


*nDesiredFrame* &nbsp;&nbsp;  
Type: DWORD  

  
Frame sought.  


  
### Return value

Type: DWORD
  
Returns the bit position; on failure, returns 0.  
  
## Remarks  
  
This function calculates the bit offset of a given frame within an XMA block or set of blocks.  It returns 0 with a failure. The pointer to the XMA block(s) uses the ``pXmadata`` parameter.  For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).  
  
## Requirements  
  
**Header:** xma2defs.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also
[Audio Overview](../reference\chat\gamechat2\classes\post_decode_audio_sink_stream\methods/post_decode_audio_sink_stream_can_receive_audio_from_source_stream.md)

[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



