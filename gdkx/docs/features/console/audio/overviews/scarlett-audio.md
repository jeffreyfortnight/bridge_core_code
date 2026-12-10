---
author: M-Stahl
title: "Overview of Xbox Series X&#124;S audio hardware"
description: "Provides an overview of Xbox Series X&#124;S audio hardware."
kindex: Overview of Xbox Series X&#124;S Audio Hardware
ms.author: algren
ms.topic: article
edited: 10/28/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Overview of Xbox Series X&#124;S audio hardware 

Use this feature to decode audio for Xbox Series X&#124;S consoles. Xbox Series X&#124;S audio design principles contain four parts as shown in the following screenshot. 

 **Figure 1.   Hardware-accelerated audio components of Xbox Series X&#124;S audio co-processor design principles.**

![Screenshot of the hardware-accelerated audio components of Xbox Series X&#124;S consoles](scarlett_overview.png)

## Decoding audio

Audio decoding improves the pitch, quality, and sampling of a title's audio as shown in the following screenshot.

**Figure 2.   Audio Decoder Features that are available for Xbox Series X&#124;S consoles.**

![Screenshot of the Audio Decoder Features that are available for Xbox Series X&#124;S consoles](audio_decoder_features.png)

For more information about audio for Xbox consoles and Windows devices, see [Audio overview](audio.md).


## Opus Codec
The Xbox One family of consoles used XMA for hardware offload decoding. The Xbox Series X&#124;S generation of consoles uses Opus hardware offload decoding by using the Xbox Audio Processing Unit (XAPU) API. For more information, see [XAPU](xapu-overview.md). 

Opus is a royalty-free, audio compression codec that's designed to efficiently code speech and general audio into a single format. Opus is low-latency. In internal evaluations, Opus surpasses XMA in quality and file-size compression ratio. Opus incorporates Skype's SILK codec and [Xilph.Org's CELT codec](https://wiki.xiph.org/CELT_LCA) as shown in the following screenshot. 

**Figure 3.   A breakdown of Opus Compression Format Basics, which includes the CELT codec, SILK codec, and a hybrid of the two.** 

![Screenshot of Opus Compression format basics](opus_compression_format_basis.png)

While Opus is an impressive audio compression codec, the downside is that it's too computationally expensive for a CPU that's simultaneously running multiple streams. To solve this problem, Xbox Series X&#124;S consoles have a new co-processor. Your title benefits from a premium audio codec, and there are CPU cycles that are left over to innovate in other areas. 

Xbox One family of consoles and Xbox Series X&#124;S consoles have different audio decoder architectures as shown in the following screenshot. By eliminating one memory hop between the output of the audio decoder and the high quality sample rate converter, Xbox Series X&#124;S hardware streamlines your titles' audio buffers to users who have minimal latency.
 

**Figure 4.   The audio decoder architecture in Xbox One family of consoles and Xbox Series X&#124;S consoles.**

![Screenshot of the audio decoder architecture in Xbox One family of consoles and Xbox Series X&#124;S consoles](audio_decoder_architecture.png)

 

### Comparing noise reduction between Opus and XMA

A file is encoded and decoded by using Opus set at 64-bit as shown in the following screenshot. The same sound is encoded and decoded by using XMA at 64-bit and 128-bit as shown in the following screenshots. At 64-bit, XMA's quality and noise degrades. 

> [!NOTE]
> To achieve the same quality of noise reduction of Opus when set at 64-bit, set XMA quality settings to 128-bit. 

**Figure 5.   Sound file encoded and decoded by using Opus set at 64-bit.** 

![Screenshot of Opus quality settings set at 64-bit](opus_64_bit_spectrogram.png)

**Figure 6.   Sound file encoded and decoded by using XMA set at 64-bit.** 

![Screenshot of the XMA quality settings set at 64-bit](xma_64_bit_spectrogram.png)

**Figure 7.   Sound file encoded and decoded by using XMA set at 128-bit.** 

![Screenshot of the XMA quality settings set at 128-bit](xma_128_bit_spectrogram.png)


### Improving the sample rate converter
A High-Quality Sample Rate Convertor (HSRC) works with the hardware decoding functionality (Opus). Opus hardware offloads decoding with the HSRC feature to change pitch as shown in the following screenshot. You can see improved output quality compared to SHAPE.

> [!NOTE]
> SHAPE is still supported in Xbox Series X&#124;S consoles for backward compatibility titles.

**Figure 8.   Pitch change in a sound file on an Xbox One console by using XMA and the HSRC feature.**

![Screenshot of the pitch changing in a sound file on an Xbox One console by using XMA and the HSRC feature](durango_pitch_shift.png)

**Figure 9.   Pitch change in a sound file on a Xbox Series X&#124;S console by using Opus and the HSRC feature.**

![Screenshot of the pitch changing in a sound file on a Xbox Series X&#124;S console by using Opus and the HSRC feature](scarlett_pitch_shift.png)

## Acoustics
Future releases will support new features to enhance the quality of sound encoding and decoding on Xbox Series X&#124;S consoles, such as the overview shown in the following screenshot. 

**Figure 10.   Features that will be available in future releases to enhance audio acoustics.**

![Screenshot of the features that will be available in future releases](CFPU2.png)


## See also

[Audio](../features\console\audio/gc-audio-toc.md)

[XAPU Overview](xapu-overview.md)

[XDSP Overview](xdsp-overview.md)

[Opus Codec (External link)](https://opus-codec.org/)

