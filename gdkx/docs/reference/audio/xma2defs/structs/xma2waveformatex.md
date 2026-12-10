---
author: M-Stahl
title: "XMA2WAVEFORMATEX"
description: "The recommended way to express format information for XMA2 files."
kindex: XMA2WAVEFORMATEX
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# XMA2WAVEFORMATEX  

The recommended way to express the format information for XMA2 files.  

## Syntax  
  
```cpp
typedef struct XMA2WAVEFORMATEX {  
    WAVEFORMATEX wfx;  
    WORD NumStreams;  
    DWORD ChannelMask;  
    DWORD SamplesEncoded;  
    DWORD BytesPerBlock;  
    DWORD PlayBegin;  
    DWORD PlayLength;  
    DWORD LoopBegin;  
    DWORD LoopLength;  
    BYTE LoopCount;  
    BYTE EncoderVersion;  
    WORD BlockCount;  
} XMA2WAVEFORMATEX  
```
  
### Members  
  
*wfx*  
Type: WAVEFORMATEX  
  
A WAVEFORMATEX structure.  
  
*NumStreams*  
Type: WORD  
  
Number of audio streams: 1 or 2 channels each.  
  
*ChannelMask*  
Type: DWORD  
  
Spatial positions of the channels in this file. Refer to the XMA_SPEAKER* macros.  
  
*SamplesEncoded*  
Type: DWORD  
  
Total number of PCM samples the file decodes to.  
  
*BytesPerBlock*  
Type: DWORD  
  
XMA block's size. The last block might be shorter.  
  
*PlayBegin*  
Type: DWORD  
  
First valid sample in the decoded audio.  
  
*PlayLength*  
Type: DWORD  
  
Length of the valid part of the decoded audio.  
  
*LoopBegin*  
Type: DWORD  
  
Beginning of the loop in decoded samples. 
 
 
  
*LoopLength*  
Type: DWORD  
  
Length of the loop  in decoded samples.  
 

  
*LoopCount*  
Type: BYTE  
  
Number of loop repetitions; 255 = infinite.  
  
*EncoderVersion*  
Type: BYTE  
  
Version of the XMA encoder that generated the file.  
  
*BlockCount*  
Type: WORD  
  
Number of XMA blocks in a file, which is also the number of entries in its seek table.
  
## Remarks  
  
This structure is fully compliant with the *WAVEFORMATEX* standard and contains all the information that is needed to parse and manage *XMA2* files in a compact manner.  

The XMA2 format is compatible with Xbox 360, and the seek table needs to be ULONG byte&ndash;swapped for Xbox One. If the input is a *WAVE* file, then the output can be used without alteration. To byte-swap the seek table, use the following lines of code. 

```
        for(UINT32 i = 0;(i < xmaformat->BlockCount);i++)
        {
           rgpXMASeekTable[i] = _byteswap_ulong(rgpXMASeekTable[i]);
        } 
```
  
Consider adding lines of code to your app, for testing the functionality, then perhaps writing a separate tool for performing the swap so that no pre-processing is required of your app.  

## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [XMA2 overview](../features\console\audio\overviews/xma2-overview.md)

## See also

[Overview of XMA2](../features\console\audio\overviews/xma2-overview.md)

[XMA2WAVEFORMAT](./xma2waveformat.md)

[XMA2WAVEFORMATEX](./xma2waveformat.md)

[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)



