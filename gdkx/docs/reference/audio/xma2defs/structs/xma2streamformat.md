---
author: M-Stahl
title: "XMA2STREAMFORMAT"
description: "Structure used in XMA2WAVEFORMAT for per-stream data."
kindex: XMA2STREAMFORMAT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# XMA2STREAMFORMAT  

Used in XMA2WAVEFORMAT for per-stream data.  

## Syntax  
  
```cpp
typedef struct XMA2STREAMFORMAT {  
    BYTE Channels;  
    BYTE RESERVED;  
    WORD ChannelMask;  
} XMA2STREAMFORMAT  
```
  
### Members  
  
*Channels*  
Type: BYTE  
  
Number of channels (1 or 2) in the stream.  
  
*RESERVED*  
Type: BYTE  
  
Reserved.  
  
*ChannelMask*  
Type: WORD  
  
Spatial positions of the channels in the stream.  
  
The least-significant bit corresponds to the front-left speaker, the next least-significant bit corresponds to the front-right speaker, and so on. The bits, in the order of significance, are defined as follows.  

| Speaker position | Flag bit |  
| --- | --- |  
| SPEAKER_FRONT_LEFT | 0x1 |  
| SPEAKER_FRONT_RIGHT | 0x2 |  
| SPEAKER_FRONT_CENTER | 0x4 |  
| SPEAKER_LOW_FREQUENCY | 0x8 |  
| SPEAKER_BACK_LEFT | 0x10 |  
| SPEAKER_BACK_RIGHT | 0x20 |  
| SPEAKER_FRONT_LEFT_OF_CENTER | 0x40 |  
| SPEAKER_FRONT_RIGHT_OF_CENTER | 0x80 |  
| SPEAKER_BACK_CENTER | 0x100 |  
| SPEAKER_SIDE_LEFT | 0x200 |  
| SPEAKER_SIDE_RIGHT | 0x400 |  
| SPEAKER_TOP_CENTER | 0x800 |  
| SPEAKER_TOP_FRONT_LEFT | 0x1000 |  
| SPEAKER_TOP_FRONT_CENTER | 0x2000 |  
| SPEAKER_TOP_FRONT_RIGHT | 0x4000 |  
| SPEAKER_TOP_BACK_LEFT | 0x8000 |  
| SPEAKER_TOP_BACK_CENTER | 0x10000 |  
| SPEAKER_TOP_BACK_RIGHT | 0x20000 |  
| SPEAKER_ALL | 0x80000000 (used to specify any possible permutation of speaker configurations) |  
  
The following speaker configurations are defined.  

| Speaker configuration | Flag bits set |  
| --- | --- |  
| KSAUDIO_SPEAKER_MONO | (SPEAKER_FRONT_CENTER) |  
| KSAUDIO_SPEAKER_STEREO | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT) |  
| KSAUDIO_SPEAKER_QUAD | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_BACK_LEFT \| SPEAKER_BACK_RIGHT) |  
| KSAUDIO_SPEAKER_SURROUND | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_FRONT_CENTER \| SPEAKER_BACK_CENTER) |  
| KSAUDIO_SPEAKER_5POINT1 | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_FRONT_CENTER \| SPEAKER_LOW_FREQUENCY \| \ SPEAKER_BACK_LEFT \| SPEAKER_BACK_RIGHT) |  
| KSAUDIO_SPEAKER_7POINT1 | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_FRONT_CENTER \| SPEAKER_LOW_FREQUENCY \| \ SPEAKER_BACK_LEFT \| SPEAKER_BACK_RIGHT \| \ SPEAKER_FRONT_LEFT_OF_CENTER \| SPEAKER_FRONT_RIGHT_OF_CENTER) |  
| KSAUDIO_SPEAKER_5POINT1_SURROUND | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_FRONT_CENTER \| SPEAKER_LOW_FREQUENCY \| \ SPEAKER_SIDE_LEFT \| SPEAKER_SIDE_RIGHT) |  
| KSAUDIO_SPEAKER_7POINT1_SURROUND | (SPEAKER_FRONT_LEFT \| SPEAKER_FRONT_RIGHT \| \ SPEAKER_FRONT_CENTER \| SPEAKER_LOW_FREQUENCY \| \ SPEAKER_BACK_LEFT \| SPEAKER_BACK_RIGHT \| \ SPEAKER_SIDE_LEFT \| SPEAKER_SIDE_RIGHT) |  
  
The following DVD speaker positions are defined.  

| Speaker position | Flag bit |  
| --- | --- |  
| KSAUDIO_SPEAKER_GROUND_FRONT_LEFT | SPEAKER_FRONT_LEFT |  
| KSAUDIO_SPEAKER_GROUND_FRONT_CENTER | SPEAKER_FRONT_CENTER |  
| KSAUDIO_SPEAKER_GROUND_FRONT_RIGHT | SPEAKER_FRONT_RIGHT |  
| KSAUDIO_SPEAKER_GROUND_REAR_LEFT | SPEAKER_BACK_LEFT |  
| KSAUDIO_SPEAKER_GROUND_REAR_RIGHT | SPEAKER_BACK_RIGHT |  
| KSAUDIO_SPEAKER_TOP_MIDDLE | SPEAKER_TOP_CENTER |  
| KSAUDIO_SPEAKER_SUPER_WOOFER | SPEAKER_LOW_FREQUENCY |  
  
  
## Remarks

This structure is used in ``XMA2WAVEFORMAT`` for per-stream data. As shown in the code example below, ``Channels`` refer to the number of channels in the stream. ``ChannelMask`` is for spatial positions of the channels in the stream.

```cpp
typedef struct XMA2STREAMFORMAT
{
    BYTE Channels;           // Number of channels in the stream (1 or 2)
    BYTE RESERVED;           // Reserved for future use
    WORD ChannelMask;        // Spatial positions of the channels in the stream
} XMA2STREAMFORMAT;

```
For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



