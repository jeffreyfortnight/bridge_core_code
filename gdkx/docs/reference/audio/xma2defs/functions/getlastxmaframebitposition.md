---
author: M-Stahl
title: "GetLastXmaFrameBitPosition"
description: "Calculates the bit offset of the last complete frame in an XMA block or a set of blocks."
kindex: GetLastXmaFrameBitPosition
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetLastXmaFrameBitPosition  

Calculates the bit offset of the last complete frame in an Xbox Media Audio (XMA) block or in a set of blocks.  

## Syntax  
  
```cpp
DWORD GetLastXmaFrameBitPosition(  
         const BYTE* pXmaData,  
         DWORD nXmaDataBytes,  
         DWORD nStreamIndex  
)  
```  
  
### Parameters  
  
*pXmaData* &nbsp;&nbsp;\_In\_bytecount\_(nXmaDataBytes)  
Type: BYTE*  

  
Pointer to XMA blocks.  


*nXmaDataBytes* &nbsp;&nbsp;  
Type: DWORD  

  
Size of pXmaData in bytes.  


*nStreamIndex* &nbsp;&nbsp;  
Type: DWORD  

  
Stream within which to seek.  


  
### Return value
Type: DWORD
  
The bit offset.  
  
## Remarks  
  
This function calculates the bit offset of the last complete frame in an XMA block or set of blocks. For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md). 
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



