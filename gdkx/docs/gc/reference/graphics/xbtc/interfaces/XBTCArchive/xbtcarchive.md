---
author: sdgmiller
title: "XBTCArchive (Interface contents)"
description: "Represents an Xbox Texture Compressor (XBTC) archive."
kindex: XBTCArchive
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive
  
Represents an Xbox Texture Compressor (XBTC) archive.
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp  
class XBTCArchive : public XBTCRefCountedResource  
```  
  
<a id="publicmethodsSection"></a>
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XBTCArchive::GetBaseTextureSize](./methods/xbtcarchive_getbasetexturesize.md) | Returns the uncompressed size of the first stream associated with a texture. |  
| [XBTCArchive::GetResourceBaseStreamIndex](./methods/xbtcarchive_getresourcebasestreamindex.md) | Gets the index of the first stream associated with a texture. |  
| [XBTCArchive::GetResourceCompressedSize](./methods/xbtcarchive_getresourcecompressedsize.md) | Gets the total compressed size of the streams for a texture. |  
| [XBTCArchive::GetResourceCount](./methods/xbtcarchive_getresourcecount.md) | Gets the number of textures in an archive. |  
| [XBTCArchive::GetResourceStreamCount](./methods/xbtcarchive_getresourcestreamcount.md) | Gets the number of streams for a texture. |  
| [XBTCArchive::GetResourceStreamDataStart](./methods/xbtcarchive_getresourcestreamdatastart.md) | Gets the starting byte address of the stream data for a texture. |  
| [XBTCArchive::GetStreamCount](./methods/xbtcarchive_getstreamcount.md) | Gets the number of streams in an archive. |  
| [XBTCArchive::GetStreamInfo](./methods/xbtcarchive_getstreaminfo.md) | Gets information about a stream in an archive. |  
| [XBTCArchive::GetTextureInfo](./methods/xbtcarchive_gettextureinfo.md) | Gets information about a texture in an archive. |  
| [XBTCArchive::GetTextureOffset](./methods/xbtcarchive_gettextureoffset.md) | Gets information about stream data for a texture in an archive. |  
  
  
<a id="remarksSection"></a>
  
## Remarks
  
This class represents an XBTC archive. The `XBTCArchive` class is the base class for the [XBTCArchiveReader](../XBTCArchiveReader/xbtcarchivereader.md) and [XBTCArchiveWriter](../XBTCArchiveWriter/xbtcarchivewriter.md) classes. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTCCreateArchive](../../functions/xbtccreatearchive.md)  
[Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor)  
[XBTCRefCountedResource](../XBTCRefCountedResource/xbtcrefcountedresource.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


