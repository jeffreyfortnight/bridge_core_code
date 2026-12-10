---
author: sdgmiller
title: "OpenFromFile"
description: "Parses an archive header from a file pointer and allocates memory for the header."
kindex: XBTCArchiveReader::OpenFromFile
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::OpenFromFile  

Parses an archive header from a file pointer and allocates memory for the header.    

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
bool OpenFromFile(  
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

Type: bool
  
Returns true if the archive file was successfully opened; returns false otherwise.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCArchiveReader_OpenFromFile` parses an archive header from a file pointer and allocates memory for the header.  
This method is used by `XBTCArchiveReader_IsValid`.  
For more information about `XBTCArchiveReader_IsValid`, see [XBTCArchiveReader_IsValid](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md).
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  
  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
   


