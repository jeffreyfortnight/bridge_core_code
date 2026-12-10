---
author: sdgmiller
title: "IsValidArchive"
description: "Tests if the file path is a valid archive and returns the amount of the file to read and opens the archive."
kindex: XBTCArchiveReader::IsValidArchive
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::IsValidArchive  

Tests if the file path is a valid archive and returns the amount of the file to read and opens the archive.   

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
size_t IsValidArchive(  
         const wchar_t* ArchiveFilePath  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*ArchiveFilePath* &nbsp;&nbsp;  
Type: wchar_t\*  
  
Path to the archive file.    
  
<a id="retvalSection"></a>
  
### Return value
  
Type: size_t
  
Returns the amount of the file to read.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCArchiveReader_IsValidArchive` tests that the file is present and that it represents a valid XBTC archive.
This method should be used with `OpenFromFile()`. 
For more information about the OpenFromFile() method, see [XBTCArchiveReader_OpenFromFile](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md).
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  
  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


