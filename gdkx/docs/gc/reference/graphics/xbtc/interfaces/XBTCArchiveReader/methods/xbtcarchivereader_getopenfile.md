---
author: sdgmiller
title: "GetOpenFile"
description: "Returns a C-style file pointer (FILE*) associated with the open archive."
kindex: XBTCArchiveReader::GetOpenFile
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetOpenFile  

Returns a C-style file pointer (FILE*) associated with the open archive. This allows explicit seeking to and reading of compressed resources. This API is not compatible with DirectStorage.

## Syntax  
  
```cpp
FILE* GetOpenFile(  
)  
```  
  
### Parameters  
  
  
### Return value  
Type: FILE*
  
A handle to the open file if the archive is open and valid. Returns NULL if no archive is open.
  
  
## Requirements  
  
**Header:** XBTC.h  
  

**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)

