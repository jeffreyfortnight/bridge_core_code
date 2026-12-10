---
author: M-Stahl
title: "ADPCM overview"
description: "Describes Adaptive Differential Pulse Code Modulation (ADPCM) compression."
ms.assetid: aaa93e94-27b0-3f64-352b-690a147143d0
kindex:
- ADPCM overview
- ADPCM encoding
- ADPCM decoding
ms.author: algren
ms.topic: article
edited: 06/19/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of ADPCM 
   
  
Adaptive Differential Pulse Code Modulation (ADPCM) is a lossy compression format. This means that some data is altered and lost during compression. ADPCM can achieve compression ratios of up to 4:1.   
   
  
The implementation of ADPCM for `XAudio2` provides additional features to specify the size of the compression sample block. The audio designer can use ADPCM to choose a setting that's an appropriate compromise among size, quality, and resolution (for placing loop points).   
   
  
Because `XAudio2` implements ADPCM compression with a configurable sample block size, `XAudio2` ADPCM isn't compatible with previous ADPCM formats, such as IMA ADPCM and Microsoft ADPCM. `XAudio2` requires ADPCM content that's created with its own ADPCM command-line encoder tool. Conversely, decoding content that's encoded in the `XAudio2` ADPCM format requires explicit support for an external audio authoring or rendering engine.   
 
<a id="ID4EY"></a>

   

## ADPCM encoding  
  
Encode audio data to ADPCM by using the [ADPCM command-line encoder](../tools/adpcmencoder-tools.md) tool.   
  
<a id="ID4EDB"></a>

   

## ADPCM playback  
  
Use `XAudio2` to play back ADPCM audio on Xbox One. To do so, begin by initializing a [WAVEFORMATEX](/windows/desktop/api/mmreg/ns-mmreg-waveformatex) structure with ADPCM-specific values and then pass that structure as an argument to [IXAudio2::CreateSourceVoice](/windows/desktop/api/xaudio2/nf-xaudio2-ixaudio2-createsourcevoice) when you create a source voice. For an example of loading and playing a sound in `XAudio2`, see [How to: Play a Sound with XAudio2](https://docs.microsoft.com/windows/win32/api/).aspx).   
  
## See also  
[Overview of XAudio2](xaudio2-overview.md)  
[Use XAudio2 to play a sound](./xaudio2-play-sound.md)  
[ADPCM command-line encoder](../tools/adpcmencoder-tools.md)  


