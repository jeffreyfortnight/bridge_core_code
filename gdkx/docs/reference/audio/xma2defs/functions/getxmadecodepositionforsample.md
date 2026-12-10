---
author: M-Stahl
title: "GetXmaDecodePositionForSample"
description: "Obtains the information needed to make the decoder generate audio starting at a specified sample position relative to the beginning of the specified XMA block."
kindex: GetXmaDecodePositionForSample
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaDecodePositionForSample  

Obtains data needed to make the decoder generate audio starting at a specified sample position relative to the beginning of the specified Xbox Media Audio (XMA) block. 

## Syntax  
  
```cpp
HRESULT GetXmaDecodePositionForSample(  
         const BYTE* pXmaData,  
         DWORD nXmaDataBytes,  
         DWORD nStreamIndex,  
         DWORD nDesiredSample,  
         DWORD* pnBitOffset,  
         DWORD* pnSubFrame  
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


*nDesiredSample* &nbsp;&nbsp;  
Type: DWORD  

  
Sample sought.  


*pnBitOffset* &nbsp;&nbsp;\_Out\_  
Type: DWORD*  

  
Returns the bit offset within pXmaData of the frame that contains the sample sought.  


*pnSubFrame* &nbsp;&nbsp;\_Out\_  
Type: DWORD*  

  
Returns the subframe that contains the sample.  


  
### Return value

Type: HRESULT
  
Success ``S_OK`` or error ``E_FAIL`` code.  
  
## Remarks  
  
This function obtains data needed to make the decoder generate audio starting at a given sample position relative to the beginning of the given XMA block. This includes the bit offset of the appropriate frame and the right subframe within that frame. The data can be passed directly to the ``XMAPlaybackSetDecodePosition`` function. For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md). 
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



