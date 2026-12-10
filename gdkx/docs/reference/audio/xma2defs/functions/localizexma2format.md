---
author: M-Stahl
title: "LocalizeXma2Format"
description: "Modifies an XMA2WAVEFORMATEX structure in place to comply with the current platform's byte-ordering rules (little-endian or big-endian)."
kindex: LocalizeXma2Format
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# LocalizeXma2Format  

This modifies an ``XMA2WAVEFORMATEX`` structure in place in order to comply with the current platform's byte-ordering rules (little-endian or big-endian).  

## Syntax  
  
```cpp
HRESULT LocalizeXma2Format(  
         XMA2WAVEFORMATEX* pXma2Format  
)  
```  
  
### Parameters  
  
*pXma2Format* &nbsp;&nbsp;\_Inout\_  
Type: [XMA2WAVEFORMATEX*](../structs/xma2waveformatex.md)  

  
Pointer to the XMA2WAVEFORMATEX structure to be updated.  


  
### Return value

Type: HRESULT
  
Success ``S_OK`` or error ``E_FAIL`` code.   
  
## Remarks  
  
This is an inline function that modifies an ``XMA2WAVEFORMATEX`` structure in place  to comply with the current platform's byte-ordering rules (little-endian or big-endian). For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).   
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



