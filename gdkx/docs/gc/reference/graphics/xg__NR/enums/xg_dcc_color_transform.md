---
author: sdgmiller
title: "XG_DCC_COLOR_TRANSFORM (Xbox One family)"
description: "Establishes the color transformation performed before Delta Color Compression (DCC)."
ms.assetid: T:Windows.Xbox.NativeReference.XG_DCC_COLOR_TRANSFORM
kindex: XG_DCC_COLOR_TRANSFORM enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_DCC_COLOR_TRANSFORM (Xbox One family)  
  
Establishes the color transformation performed before Delta Color Compression (DCC).  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef enum XG_DCC_COLOR_TRANSFORM
{
    XG_DCC_COLOR_TRANSFORM_AUTO_TEXTURE_COMPATIBLE = 0,
    XG_DCC_COLOR_TRANSFORM_NONE_TEXTURE_COMPATIBLE = 1,
    XG_DCC_COLOR_TRANSFORM_LSC_CORRELATED = 2,
    XG_DCC_COLOR_TRANSFORM_MSC_CORRELATED = 3
} XG_DCC_COLOR_TRANSFORM  
```
  
<a id="constantsSection"></a>
  
## Constants
  
| Constant | Description |  
| --- | --- |  
| XG_DCC_COLOR_TRANSFORM_AUTO_TEXTURE_COMPATIBLE | The DCC hardware performs a transformation based on the pixel format before compression, and the best transform is determined automatically. This setting is the default and compatible with texture sampling from DCC-compressed textures. |  
| XG_DCC_COLOR_TRANSFORM_NONE_TEXTURE_COMPATIBLE | The DCC hardware performs no color transformation before compression. This setting is typically used when the usage is atypical, such as when DCC is used for 1-channel or 2-channel textures or for color encodings such as 565 or 4444. This setting is compatible with texture sampling from DCC-compressed textures. |  
| XG_DCC_COLOR_TRANSFORM_LSC_CORRELATED | The DCC hardware performs a color transformation based on the least-significant channel before compression. This setting is typically used for ABGR, ARGB, BRG, or RGB surfaces (alpha is not present or is on the most-significant channel) and is incompatible with texture sampling. |  
| XG_DCC_COLOR_TRANSFORM_MSC_CORRELATED | The DCC hardware performs a color transformation based on the most-significant channel before compression. This setting is typically used for BGRA or RGBA surfaces (alpha on the least-significant channel) and is incompatible with texture sampling. |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used by the [XG_DCC_OPTIONS](../structs/xg_dcc_options.md) structure to establish the color transformation performed before Delta Color Compression (DCC). The `XG_DCC_OPTIONS` structure is used by the [XGEncodeDCC](../functions/xgencodedcc.md) and [XGDecodeDCC](../functions/xgdecodedcc.md) functions to, respectively, encode and decode a delta color-compressed surface. For more information, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG_DCC_COMPRESSION_LEVEL](./xg_dcc_compression_level.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


