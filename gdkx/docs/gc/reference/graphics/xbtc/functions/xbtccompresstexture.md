---
author: sdgmiller
title: "XBTCCompressTexture"
description: "Compresses a tiled texture and appends it to the archive."
kindex: XBTCCompressTexture
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCompressTexture  
  
Compresses a tiled texture and appends it to the archive  
  

## Syntax  
  
```cpp
HRESULT XBTCCompressTexture(  
         XBTCArchiveWriter* pArchive,  
         XBTC_COMPRESSION_STATS* pStats,  
         const XBTCTextureContainer* pTextureContainer,  
         size_t MipStreams,  
         XBTC_STREAM_GRANULARITY Granularity,  
         XBTC_COMPRESSION_FLAGS Flags,  
         size_t Loss = 0  
)  
```  
  
### Parameters  
  
*pArchive* &nbsp;&nbsp;\_Inout\_  
Type: [XBTCArchiveWriter](../interfaces/XBTCArchiveWriter/xbtcarchivewriter.md)\*  
  
A pointer to an `XBTCArchiveWriter` instance.
  
*pStats* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XBTC_COMPRESSION_STATS*](../structs/xbtc_compression_stats.md)  
  
On return contains statistics for the compression operation.    
  
*pTextureContainer* &nbsp;&nbsp;\_In\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)\*  
  
A pointer to an `XBTCTextureContainer`.
  
*MipStreams* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Number of streamable levels of detail (LODs) after the base texture.    

*Granularity* &nbsp;&nbsp;\_In\_  
Type: [XBTC_STREAM_GRANULARITY](../enums/xbtc_stream_granularity.md)  

Specifies the streaming granularity size. If not streaming, specify XBTC_STREAM_GRANULARITY_WHOLE_MIPS.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md)  
  
Texture compression options.
  
*Loss* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Level of loss in compression from 0-15. More loss will improve compression ratios.  
Loss of 0 (lossless) will not re-encode a BC texture with rate distortion optimization.
If the texture is re-encoded, the contents of the pTextureContainer will be overwritten.
Loss will never be introduced for non-BC textures.
  
### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.
  
## Remarks  
  
`XBTCCompressTexture` compresses the tiled source texture and appends it to the archive.  
For more information about compression settings, see [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md) 
  


