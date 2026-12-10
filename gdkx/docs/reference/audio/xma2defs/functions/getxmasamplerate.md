---
author: M-Stahl
title: "GetXmaSampleRate"
description: "Obtains the legal XMA sample rate (24, 32, 44.1, or 48 KHz) that corresponds to a generic sample rate."
kindex: GetXmaSampleRate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaSampleRate  

This function obtains the legal Xbox Media Audio (XMA) sample rate (24, 32, 44.1, or 48 KHz) that corresponds to a generic sample rate.  

## Syntax  
  
```cpp
DWORD GetXmaSampleRate(  
         DWORD dwGeneralRate  
)  
```  
  
### Parameters  
  
*dwGeneralRate* &nbsp;&nbsp;  
Type: DWORD  

  
Generic sample rate.  


  
### Return value

Type: DWORD
  
The sample rate.   
  
## Remarks  
  
``GetXmaSampleRate`` is an inline helper function. The default XMA rate for all rates above 44100 Hz is 48000 Hz. For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md). 
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



