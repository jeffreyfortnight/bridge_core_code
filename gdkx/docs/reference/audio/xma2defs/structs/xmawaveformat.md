---
author: M-Stahl
title: "XMAWAVEFORMAT"
description: "Structure of the legacy XMA1 format."
kindex: XMAWAVEFORMAT
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# XMAWAVEFORMAT  

Structure of the legacy XMA1 format.  

## Syntax  
  
```cpp
typedef struct XMAWAVEFORMAT {  
    WORD FormatTag;  
    WORD BitsPerSample;  
    WORD EncodeOptions;  
    WORD LargestSkip;  
    WORD NumStreams;  
    BYTE LoopCount;  
    BYTE Version;  
    XMASTREAMFORMAT XmaStreams[1];  
} XMAWAVEFORMAT  
```
  
### Members  
  
*FormatTag*  
Type: WORD  
  
Audio format type. Always WAVE_FORMAT_XMA.  
  
*BitsPerSample*  
Type: WORD  
  
Bit depth. Currently, required to be 16.  
  
*EncodeOptions*  
Type: WORD  
  
Options for the Xbox Media Audio (XMA) encoder and decoder.  
  
*LargestSkip*  
Type: WORD  
  
Largest skip used in interleaving streams.  
  
*NumStreams*  
Type: WORD  
  
Number of interleaved audio streams.  
  
*LoopCount*  
Type: BYTE  
  
Number of loop repetitions; 255 = infinite.  
  
*Version*  
Type: BYTE  
  
The version of the XMA encoder that generated the file. For XMA2 files, the version is always 3 or later. 

 
*XmaStreams*  
Type: [XMASTREAMFORMAT](./xmastreamformat.md)[1]  
  
Per-stream format information; the actual array length is in the NumStreams field.  
  
  
## Remarks

> [!NOTE]
> This is a legacy XMA1 format structure. The information provided should be used for reference only and not be used in new content. 

``XMAWAVEFORMAT`` was the structure used in XMA version 1 files.  ``XMA2WAVEFORMAT`` was used in early XMA2 files. It is not placed in the usual *fmt* RIFF chunk but in its own XMA2 chunk. For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see *The sound of the future*: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).

    
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



