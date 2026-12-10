---
author: M-Stahl
title: "XAudio2 Overview"
description: "Describes XAudio2, the low-level API set that has replaced XAudio and DirectSound."
ms.assetid: 2cec99d3-b186-18cf-09e5-3515db6b3f89
kindex:
- XAudio2 overview
- loudness, measuring
- XAPOFX, XDK-specific effects
ms.author: algren
ms.topic: article
edited: 07/06/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of XAudio2  
  
XAudio2 is a low-level audio API architecture that provides a signal processing and mixing foundation for games.  
  
<a id="ID4EW"></a>
  
## When to use XAudio2  
  
XAudio2 is primarily intended to develop high-performance audio engines for games. If you want to add sound effects and background music to your games, XAudio2 offers an audio graph; a mixing engine with low latency and with support for dynamic buffers; synchronous, sample-accurate playback; and implicit source rate conversion. In contrast to [WASAPI](wasapi-overview.md), XAudio2 requires only a minimum amount of code, even for complex audio solutions.  
  
XAudio2 is a cross-platform API set. For more information, see [Getting started with XAudio2](https://docs.microsoft.com/windows/win32/api/).aspx).  
  
<a id="ID4ERB"></a>
  
## Pause and resume  
  
To correctly pause XAudio2&mdash;such as required by the user when the title is entering suspend mode&mdash;the title calls [StopEngine](/windows/desktop/api/xaudio2/nf-xaudio2-ixaudio2-stopengine). During the **resume** operation, a call must be made to [StartEngine](/windows/desktop/api/xaudio2/nf-xaudio2-ixaudio2-startengine).  
  
<a id="ID4E6B"></a>
  
## XAPOFX effects unique to the Microsoft Game Development Kit 
  
 [XAPOFX](https://docs.microsoft.com/windows/win32/api/).aspx) is a collection of audio effects that implement the XAPO interfaces for use in XAudio2. XAPOFX contains several effects and a common mechanism for creating effect instances.  
  
The following table shows the XAPOFX effect that's unique to the Xbox One XDK.  
  
| Effect| Description| Parameter structure| Requirements|
| --| --| --| --|
| FXLoudness| This is a loudness meter that's based on the ITU-R BS.1770-3 standard. For an example of FXLoudness usage, see the SimplePlaySound sample on the Samples page of the [Xbox Game Developer (XGD)](https://developer.microsoft.com/games/xbox/partner/resources-softwaredownloads) site.<br/><br/> This effect uses the following counters to provide real-time information to [PIX](../tools\tools-console\pix/pix.md): <br/>Momentary Loudness (LUFS).<br/>Short Term Loudness (LUFS).<br/>Integrated Loudness (LUFS).<br/>Loudness Range High (LUFS).<br/>Loudness Range Low (LUFS).<br/>True Peak (dB).<br/>| [FXLOUDNESS_PARAMETERS](../reference\audio\xaudio2xbox\structs/fxloudness_parameters.md)| Supports only FLOAT32 audio formats at 48 KHz.|

## Reference API documentation

- [XAudio2Xbox (API contents)](../reference\audio\xaudio2xbox/xaudio2xbox_members.md)
  - Structures
    - [FXLOUDNESS_PARAMETERS](../reference\audio\xaudio2xbox\structs/fxloudness_parameters.md)
## See also  
[Use XAudio2 to play a sound](./xaudio2-play-sound.md)  
[Overview of ADPCM](adpcm-overview.md)  
[ADPCM command-line encoder](../tools/adpcmencoder-tools.md)



