---
author: sdgmiller
title: "WriteArchiveToFile"
description: "Saves archive contents to a file."
kindex: XBTCArchiveWriter::WriteArchiveToFile
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveWriter::WriteArchiveToFile  

Saves archive contents to a file.   
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT WriteArchiveToFile(  
         const wchar_t* filePath,  
         size_t* fileSize= nullptr  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*filePath* &nbsp;&nbsp;  
Type: wchar_t\*  
  
The destination for the saved archive file.  
  
*fileSize* &nbsp;&nbsp;  
Type: size_t\*  
  
Optionally returns the size written.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: HRESULT
  
HRESULT success or error code.
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCArchiveWrtier_WriteArchiveToFile` saves archive contents to a file. It can also return the size of the written file.
For more information about `XBTCArchiveWriter`, see [XBTCArchiveWriter](./xbtcarchivewriter_writearchivetofile.md).
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  
  
[XBTCArchive](../../XBTCArchive/xbtcarchive.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


