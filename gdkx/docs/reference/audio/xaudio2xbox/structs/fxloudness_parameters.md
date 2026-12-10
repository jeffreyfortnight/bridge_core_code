---
author: M-Stahl
title: "FXLOUDNESS_PARAMETERS"
description: "Loudness parameters for the FXLoudness FXAPO, used with IXAPOParameters::SetParameters."
kindex: FXLOUDNESS_PARAMETERS
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# FXLOUDNESS_PARAMETERS  

Loudness parameters for the FXLoudness FXAPO, used with IXAPOParameters::SetParameters.    

## Syntax  

```cpp
typedef struct FXLOUDNESS_PARAMETERS {  
    double MomentaryLUFS;  
    double ShortTermLUFS;  
    double IntegratedLUFS;  
    double RangeHigh;  
    double RangeLow;  
    float TruePeak;  
} FXLOUDNESS_PARAMETERS  
```

### Members  

*MomentaryLUFS*  
Type: double  

Momentary loudness in LUFS.  

*ShortTermLUFS*  
Type: double  

Short-term loudness in LUFS.  

*IntegratedLUFS*  
Type: double  

Integrated loudness in LUFS.  

*RangeHigh*  
Type: double  

High end of the loudness range in LUFS.  

*RangeLow*  
Type: double  

Low end of the loudness range in LUFS.  

*TruePeak*  
Type: float  

Peak of the loudness range in decibels.  

## Remarks  

Loudness Units relative to Full Scale (LUFS) is a synonym for Loudness, K-weighted, relative to Full Scale (LKFS). LUFS was introduced in EBU R128. Each LUFS unit is 1 dB. Loudness supports only FLOAT32 audio format at 48 kHz.

You can insert this optional loudness metering effect using the *CreateFX* API. It allows you to track the loudness level of different voices. The loudness data is reported through Performance Investigator for Xbox (PIX). 

> [!NOTE]
> PIX is installed only on developer kits and not on retail consoles.
 
## Requirements  

**Header:** xaudio2xbox.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [XAudio2 Overview](../features\console\audio\overviews/xaudio2-overview.md)

## See also  
[Getting started with XAudio2](/windows/win32/xaudio2/getting-started?redirectedfrom=MSDN)  
[PIX](../tools\tools-console\pix/pix.md)  
[xaudio2xbox](../reference\audio\xaudio2xbox/xaudio2xbox_members.md)



