---
author: M-Stahl
title: "GetStandardChannelMaskFromXmaMask"
description: "Converts between WAVEFORMATEXTENSIBLE channel masks and XMA channel masks."
kindex: GetStandardChannelMaskFromXmaMask
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetStandardChannelMaskFromXmaMask  

Converts between ``WAVEFORMATEXTENSIBLE`` channel masks that are combinations of ``SPEAKER_xxx`` flags defined in the *audiodef.h* file and the Xbox Media Audio (XMA) channel masks.  

## Syntax  
  
```cpp
DWORD GetStandardChannelMaskFromXmaMask(  
         BYTE bXmaMask  
)  
```  
  
### Parameters  
  
*bXmaMask* &nbsp;&nbsp;  
Type: BYTE  

  
Input byte mask.  


  
### Return value
Type: DWORD
  
Standard mask. 
  
## Remarks  
  
This function converts ``WAVEFORMATEXTENSIBLE`` channel masks that are combinations of ``SPEAKER_xxx`` flags defined in the *audiodef.h* file, XMA channel masks, and are limited to eight possible speaker positions.

As shown in the code example below, these speaker positions include left, right, center, low frequency, side left, side right, back left, and back right.

```cpp
__inline DWORD GetStandardChannelMaskFromXmaMask(BYTE bXmaMask)
{
    DWORD dwStandardMask = 0;

    if (bXmaMask & XMA_SPEAKER_LEFT)           dwStandardMask |= SPEAKER_FRONT_LEFT;
    if (bXmaMask & XMA_SPEAKER_RIGHT)          dwStandardMask |= SPEAKER_FRONT_RIGHT;
    if (bXmaMask & XMA_SPEAKER_CENTER)         dwStandardMask |= SPEAKER_FRONT_CENTER;
    if (bXmaMask & XMA_SPEAKER_LFE)            dwStandardMask |= SPEAKER_LOW_FREQUENCY;
    if (bXmaMask & XMA_SPEAKER_LEFT_SURROUND)  dwStandardMask |= SPEAKER_SIDE_LEFT;
    if (bXmaMask & XMA_SPEAKER_RIGHT_SURROUND) dwStandardMask |= SPEAKER_SIDE_RIGHT;
    if (bXmaMask & XMA_SPEAKER_LEFT_BACK)      dwStandardMask |= SPEAKER_BACK_LEFT;
    if (bXmaMask & XMA_SPEAKER_RIGHT_BACK)     dwStandardMask |= SPEAKER_BACK_RIGHT;

    return dwStandardMask;
}
```

For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).  
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also
[GetXmaChannelMaskFromStandardMask](./getxmachannelmaskfromstandardmask.md)  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



