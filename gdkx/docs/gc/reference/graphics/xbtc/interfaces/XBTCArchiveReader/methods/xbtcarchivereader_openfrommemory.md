---
author: sdgmiller
title: "OpenFromMemory"
description: "Parse an archive header in memory."
kindex: XBTCArchiveReader::OpenFromMemory
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::OpenFromMemory  

Parse an archive header in memory.    

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
bool OpenFromMemory(  
         const XBTC_ARCHIVE_HEADER* ArchiveMemory  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*ArchiveMemory* &nbsp;&nbsp;  
Type: [XBTC_ARCHIVE_HEADER*](../../../structs/xbtc_archive_header.md)  
  
The location of the archive file.    
  
<a id="retvalSection"></a>
  
### Return value
  
Type: bool
  
Returns true if the archive was successfully opened; return false otherwise.  

<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCArchiveReader_OpenfromMemory` parses an archive header in memory.  
This method is used by `XBTCArchiveReader_IsValid` and `XBTCArchiveReader_IsValidArchive`.
For more information about `XBTCArchiveReader_IsValid`, see [XBTCArchiveReader_IsValid](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md).
For more information about `XBTCArchiveReader_IsValidArchive`, see [XBTCArchiveReader_IsValidArchive](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  
  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


