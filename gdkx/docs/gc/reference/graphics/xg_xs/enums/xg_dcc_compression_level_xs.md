---
author: sdgmiller
title: "XG_DCC_COMPRESSION_LEVEL (Xbox Series consoles)"
description: "Establishes the maximum Delta Color Compression (DCC) unit size."
kindex: XG_DCC_COMPRESSION_LEVEL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_DCC_COMPRESSION_LEVEL (Xbox Series consoles)  

Establishes the maximum Delta Color Compression (DCC) unit size.  

## Syntax  
  
```cpp
typedef enum XG_DCC_COMPRESSION_LEVEL    
{  
    XG_DCC_COMPRESSION_LEVEL_64B = 0,  
    XG_DCC_COMPRESSION_LEVEL_128B_TEXTURE_COMPATIBLE = 1,  
    XG_DCC_COMPRESSION_LEVEL_256B = 2  
} XG_DCC_COMPRESSION_LEVEL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XG_DCC_COMPRESSION_LEVEL_64B | Establishes the maximum DCC unit size as 64 of 256 bytes. |  
| XG_DCC_COMPRESSION_LEVEL_128B_TEXTURE_COMPATIBLE | Establishes the maximum DCC unit size as 128 of 256 bytes: that is, the compression can span two segments. For texture-cache compatibility, this is the only supported value.  |  
| XG_DCC_COMPRESSION_LEVEL_256B | Establishes the maximum DCC unit size as 256 of 256 bytes; that is, the compression can span all four segments. |  
  
## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

