---
author: sdgmiller
title: "XBTCArchiveReader (Interface contents)"
description: "Reads an Xbox Texture Compressor (XBTC) archive."
kindex: XBTCArchiveReader
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader  
  
Reads an Xbox Texture Compressor (XBTC) archive.
  
## Syntax  
  
```cpp  
class XBTCArchiveReader : public XBTCArchive  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XBTCArchiveReader::Close](./methods/xbtcarchivereader_close.md) | Closes the archive reader. |  
| [XBTCArchiveReader::GetBaseTextureSize](./methods/xbtcarchivereader_getbasetexturesize.md) | Returns the uncompressed size of the first stream associated with a texture. |  
| [GetOpenFile](./methods/xbtcarchivereader_getopenfile.md) | Returns a C-style file pointer (FILE*) associated with the open archive. |  
| [XBTCArchiveReader::GetResourceBaseStreamIndex](./methods/xbtcarchivereader_getresourcebasestreamindex.md) | Gets the first stream index associated with a texture. |  
| [XBTCArchiveReader::GetResourceCompressedSize](./methods/xbtcarchivereader_getresourcecompressedsize.md) | Gets the total size of the compressed streams for a texture. |  
| [XBTCArchiveReader::GetResourceCount](./methods/xbtcarchivereader_getresourcecount.md) | Gets the number of textures in an archive. |  
| [GetResourceSeekOffset](./methods/xbtcarchivereader_getresourceseekoffset.md) | Gets the seek offset of the stream data for a texture. |  
| [XBTCArchiveReader::GetResourceStreamCount](./methods/xbtcarchivereader_getresourcestreamcount.md) | Gets the number of streams for a texture. |  
| [XBTCArchiveReader::GetResourceStreamDataStart](./methods/xbtcarchivereader_getresourcestreamdatastart.md) | Gets the starting byte address of the stream data for a texture. |  
| [XBTCArchiveReader::GetStreamCount](./methods/xbtcarchivereader_getstreamcount.md) | Gets the number of streams in an archive. |  
| [XBTCArchiveReader::GetStreamInfo](./methods/xbtcarchivereader_getstreaminfo.md) | Gets information about a stream in an archive. |  
| [XBTCArchiveReader::GetTextureInfo](./methods/xbtcarchivereader_gettextureinfo.md) | Gets information about a texture in an archive. |  
| [XBTCArchiveReader::GetTextureOffset](./methods/xbtcarchivereader_gettextureoffset.md) | Gets information about stream data for a texture in an archive, including the base offset for the stream data and the index of the first stream for the next texture. |  
| [IsValid](./methods/xbtcarchivereader_isvalid.md) | Checks if the archive is open and valid. |  
| [IsValidArchive](./methods/xbtcarchivereader_isvalidarchive.md) | Tests if the file path is a valid archive and returns the amount of the file to read and opens the archive. |  
| [OpenFromFile](./methods/xbtcarchivereader_openfromfile.md) | Parses an archive header from a file pointer and allocates memory for the header. |  
| [OpenFromMemory](./methods/xbtcarchivereader_openfrommemory.md) | Parse an archive header in memory. |  
| [XBTCArchiveReader constructor](./methods/xbtcarchivereader_xbtcarchivereader.md) | Creates an instance of XBTCArchiveReader. |  
  
  
## Remarks  
  
This class reads an XBTC archive. 
The `XBTCArchive` class is the base class for the [XBTCArchiveReader](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader\methods/xbtcarchivereader_xbtcarchivereader.md) and [XBTCArchiveWriter](../XBTCArchiveWriter/xbtcarchivewriter.md) classes. 
For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


