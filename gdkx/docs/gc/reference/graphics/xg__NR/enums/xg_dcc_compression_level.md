---
author: sdgmiller
title: "XG_DCC_COMPRESSION_LEVEL (Xbox One family)"
description: "Establishes the maximum Delta Color Compression (DCC) unit size."
ms.assetid: T:Windows.Xbox.NativeReference.XG_DCC_COMPRESSION_LEVEL
kindex: XG_DCC_COMPRESSION_LEVEL enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_DCC_COMPRESSION_LEVEL (Xbox One family)  
  
Establishes the maximum Delta Color Compression (DCC) unit size.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef enum XG_DCC_COMPRESSION_LEVEL
{
    XG_DCC_COMPRESSION_LEVEL_64B_TEXTURE_COMPATIBLE = 0,
    XG_DCC_COMPRESSION_LEVEL_128B = 1,
    XG_DCC_COMPRESSION_LEVEL_256B = 2
} XG_DCC_COMPRESSION_LEVEL  
```
  
<a id="constantsSection"></a>
  
## Constants
  
| Constant | Description |  
| --- | --- |  
| XG_DCC_COMPRESSION_LEVEL_64B_TEXTURE_COMPATIBLE | Establishes the maximum DCC unit size as 64 of 256 bytes. In other words, the compression can span one segment.<br/>For texture-cache compatibility, this is the only supported value. |  
| XG_DCC_COMPRESSION_LEVEL_128B | Establishes the maximum DCC unit size as 128 of 256 bytes. In other words, the compression can span two segments. |  
| XG_DCC_COMPRESSION_LEVEL_256B | Establishes the maximum DCC unit size as 256 of 256 bytes. In other words, the compression can span all four segments. |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used by the [XG_DCC_OPTIONS](../structs/xg_dcc_options.md) structure to indicate the maximum unit size for Delta Color Compression (DCC). The `XG_DCC_OPTIONS` structure is used by the [XGEncodeDCC](../functions/xgencodedcc.md) and [XGDecodeDCC](../functions/xgdecodedcc.md) functions to, respectively, encode and decode a delta color-compressed surface. For more information, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG_DCC_COLOR_TRANSFORM](./xg_dcc_color_transform.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


