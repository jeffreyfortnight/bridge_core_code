---
author: sdgmiller
title: "XG_DCC_OPTIONS (Xbox One family)"
description: "Establishes the Delta Color Compression (DCC) configuration options."
ms.assetid: T:Windows.Xbox.NativeReference.XG_DCC_OPTIONS
kindex: XG_DCC_OPTIONS structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_DCC_OPTIONS structure (Xbox One family)  
  
Establishes the Delta Color Compression (DCC) configuration options.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_DCC_OPTIONS {
    XG_DCC_COMPRESSION_LEVEL CompressionLevel;
    XG_DCC_COLOR_TRANSFORM ColorTransform;
} XG_DCC_OPTIONS  
```
  
<a id="membersSection"></a>
  
### Members
  
*CompressionLevel*  
Type: [XG_DCC_COMPRESSION_LEVEL](../enums/xg_dcc_compression_level.md)  
  
The maximum unit size for DCC.  
  
*ColorTransform*  
Type: [XG_DCC_COLOR_TRANSFORM](../enums/xg_dcc_color_transform.md)  
  
The color transformation to be performed before DCC.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by the [XGEncodeDCC](../functions/xgencodedcc.md) and [XGDecodeDCC](../functions/xgdecodedcc.md) functions to, respectively, encode and decode a delta color-compressed surface. `XGEncodeDCC` and `XGDecodeDCC` are implementations of a software DCC encoder suitable for use in tools or off-line compression. It's not a high-performance implementation suitable or intended for use during runtime.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

