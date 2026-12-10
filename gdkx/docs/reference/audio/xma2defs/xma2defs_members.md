---
author: M-Stahl
title: "XMA2Defs (API contents)"
description: "XMA2Defs APIs"
kindex: XMA2Defs
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# XMA2Defs  

XMA2Defs APIs
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [GetLastXmaFrameBitPosition](./functions/getlastxmaframebitposition.md) | Calculates the bit offset of the last complete frame in an XMA block or a set of blocks. |  
| [GetStandardChannelMaskFromXmaMask](./functions/getstandardchannelmaskfromxmamask.md) | Converts between WAVEFORMATEXTENSIBLE channel masks and XMA channel masks. |  
| [GetXmaBlockContainingSample](./functions/getxmablockcontainingsample.md) | Use a specified seek table to find the XMA block that contains a specified decoded sample. |  
| [GetXmaChannelMaskFromStandardMask](./functions/getxmachannelmaskfromstandardmask.md) | Converts between WAVEFORMATEXTENSIBLE channel masks and XMA channel masks. |  
| [GetXmaDecodePositionForSample](./functions/getxmadecodepositionforsample.md) | Obtains the information needed to make the decoder generate audio starting at a specified sample position relative to the beginning of the specified XMA block. |  
| [GetXmaFrameBitPosition](./functions/getxmaframebitposition.md) | Calculates the bit offset of a specified frame within an XMA block or a set of blocks. |  
| [GetXmaFrameLengthInBits](./functions/getxmaframelengthinbits.md) | Reads a specified frame's LengthInBits field. |  
| [GetXmaPacketFirstFrameOffsetInBits](./functions/getxmapacketfirstframeoffsetinbits.md) | Helper function for the XMA2PACKET structure. Returns the first frame offset. |  
| [GetXmaPacketFrameCount](./functions/getxmapacketframecount.md) | Helper function for the XMA2PACKET structure. Returns the packet frame count. |  
| [GetXmaPacketMetadata](./functions/getxmapacketmetadata.md) | Helper function for the XMA2PACKET structure. |  
| [GetXmaPacketSkipCount](./functions/getxmapacketskipcount.md) | Helper function for the XMA2PACKET structure. Returns the packets from other streams to skip. |  
| [GetXmaSampleRate](./functions/getxmasamplerate.md) | Obtains the legal XMA sample rate (24, 32, 44.1, or 48 KHz) that corresponds to a generic sample rate. |  
| [LocalizeXma2Format](../reference\audio\xma2defs\functions/localizexma2format.md) | Modifies an XMA2WAVEFORMATEX structure in place to comply with the current platform's byte-ordering rules (little-endian or big-endian). |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XMA2PACKET](./structs/xma2packet.md) | XMA packet structure (in big-endian form). |  
| [XMA2STREAMFORMAT](./structs/xma2streamformat.md) | Structure used in XMA2WAVEFORMAT for per-stream data. |  
| [XMA2WAVEFORMAT](./structs/xma2waveformat.md) | Legacy XMA2 format structure in big-endian byte order. |  
| [XMA2WAVEFORMATEX](./structs/xma2waveformatex.md) | The recommended way to express format information for XMA2 files. |  
| [XMASTREAMFORMAT](./structs/xmastreamformat.md) | Used in XMAWAVEFORMAT for per-stream data. |  
| [XMAWAVEFORMAT](./structs/xmawaveformat.md) | Structure of the legacy XMA1 format. |  

## Conceptual documentation

- [XMA2 overview](../features\console\audio\overviews/xma2-overview.md)

## See also

[Audio API reference](../reference\audio/gc-reference-audio-toc.md)



