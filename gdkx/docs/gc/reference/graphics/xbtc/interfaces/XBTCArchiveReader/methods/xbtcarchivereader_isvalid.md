---
author: sdgmiller
title: "IsValid"
description: "Checks if the archive is open and valid."
kindex: XBTCArchiveReader::IsValid
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::IsValid  

Checks if the archive is open and valid.   
  
<a id="syntaxSection"></a>

## Syntax  
  
```cpp
bool IsValid(  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
None.
  
<a id="retvalSection"></a>
  
### Return value
  
Type: bool
  
Returns true if the archive is open and valid; returns false otherwise.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCArchiveReader_IsValid` verifies that an archive is both open and valid.   
This method can be used with `OpenFromMemory()` and `OpenFromFile`.
For more information about `OpenFromMemory()`, see [xbtcarchivereader_openfrommemory](./xbtcarchivereader_openfrommemory.md).
For more information about `OpenFromFile`, see [xbtcarchivereader_openfromfile](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md).
  
<a id="requirementsSection"></a>
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  
  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


