---
author: M-Stahl
title: "GetXmaChannelMaskFromStandardMask"
description: "Converts between WAVEFORMATEXTENSIBLE channel masks and XMA channel masks."
kindex: GetXmaChannelMaskFromStandardMask
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaChannelMaskFromStandardMask  

Converts between ``WAVEFORMATEXTENSIBLE`` channel masks that are combinations of ``SPEAKER_xxx`` flags defined in the *audiodef.h* file, Xbox Media Audio (XMA)  channel masks, and are limited to eight possible speaker positions.

## Syntax  
  
```cpp
BYTE GetXmaChannelMaskFromStandardMask(  
         DWORD dwStandardMask  
)  
```  
  
### Parameters  
  
*dwStandardMask* &nbsp;&nbsp;  
Type: DWORD  

Standard mask.  

### Return value
Type: BYTE
  
Byte mask.
  
## Remarks

This function converts between ``WAVEFORMATEXTENSIBLE`` channel masks that are combinations of ``SPEAKER_xxx`` flags defined in the *audiodefs.h* file, XMA channel masks, and are limited to eight possible speaker positions.

As shown in the code example below, these speaker positions include left, right, center, low frequency, side left, side right, back left, and back right.

```cpp
__inline BYTE GetXmaChannelMaskFromStandardMask(DWORD dwStandardMask)
{
    BYTE bXmaMask = 0;

    if (dwStandardMask & SPEAKER_FRONT_LEFT)    bXmaMask |= XMA_SPEAKER_LEFT;
    if (dwStandardMask & SPEAKER_FRONT_RIGHT)   bXmaMask |= XMA_SPEAKER_RIGHT;
    if (dwStandardMask & SPEAKER_FRONT_CENTER)  bXmaMask |= XMA_SPEAKER_CENTER;
    if (dwStandardMask & SPEAKER_LOW_FREQUENCY) bXmaMask |= XMA_SPEAKER_LFE;
    if (dwStandardMask & SPEAKER_SIDE_LEFT)     bXmaMask |= XMA_SPEAKER_LEFT_SURROUND;
    if (dwStandardMask & SPEAKER_SIDE_RIGHT)    bXmaMask |= XMA_SPEAKER_RIGHT_SURROUND;
    if (dwStandardMask & SPEAKER_BACK_LEFT)     bXmaMask |= XMA_SPEAKER_LEFT_BACK;
    if (dwStandardMask & SPEAKER_BACK_RIGHT)    bXmaMask |= XMA_SPEAKER_RIGHT_BACK;

    return bXmaMask;
}
```

For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).

## Requirements  
  
**Header:** xma2defs.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also
[GetStandardChannelMaskFromXmaMask](./getstandardchannelmaskfromxmamask.md)  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



