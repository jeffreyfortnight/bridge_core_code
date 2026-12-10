---
author: sdgmiller
title: "D3D12XBOX_DCC_COLOR_TRANSFORM (Xbox One family)"
description: "The color transformation to be performed before Delta Color Compression is applied."
kindex: D3D12XBOX_DCC_COLOR_TRANSFORM
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DCC_COLOR_TRANSFORM (Xbox One family)  
  
The color transformation to be performed before Delta Color Compression (DCC) is applied.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DCC_COLOR_TRANSFORM
{  
    D3D12XBOX_DCC_COLOR_TRANSFORM_AUTO_TEXTURE_COMPATIBLE = 0,  
    D3D12XBOX_DCC_COLOR_TRANSFORM_NONE_TEXTURE_COMPATIBLE = 1,  
    D3D12XBOX_DCC_COLOR_TRANSFORM_LSC_CORRELATED = 2,  
    D3D12XBOX_DCC_COLOR_TRANSFORM_MSC_CORRELATED = 3  
} D3D12XBOX_DCC_COLOR_TRANSFORM  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DCC_COLOR_TRANSFORM_AUTO_TEXTURE_COMPATIBLE |  Before compression, the DCC hardware performs a color transformation that's based on the pixel format, and it automatically determines the best transform. This setting is the default and compatible with texture sampling from DCC-compressed textures. |  
| D3D12XBOX_DCC_COLOR_TRANSFORM_NONE_TEXTURE_COMPATIBLE | The DCC hardware does not perform color transformation before compression. Usually, this setting is used when the usage is atypical, such as when DCC is used for one-channel and two-channel textures or for color encodings such as 565 and 4444. This setting is compatible with texture sampling from DCC-compressed textures. |
| D3D12XBOX_DCC_COLOR_TRANSFORM_LSC_CORRELATED | Before compression, the DCC hardware performs a color transformation that's based on the least-significant channel. Typically, this setting is used for ABGR, ARGB, BRG, and RGB surfaces, when alpha is not present, or on the most-significant channel. This setting is not compatible with texture sampling. |  
| D3D12XBOX_DCC_COLOR_TRANSFORM_MSC_CORRELATED | Before compression, the DCC hardware performs a color transformation that's based on the most-significant channel. Typically, this setting is used for BGRA and RGBA surfaces (alpha on the least-significant channel). This setting is not compatible with texture sampling. |  
  
## Remarks  
  
`D3D12XBOX_DCC_COLOR_TRANSFORM` is used in the `D3D12XBOX_DCC_OPTIONS` structure. 
This structure is passed to [CreateCommittedResourceX](../interfaces/id3d12device/methods/id3d12device_createcommittedresourcex.md) or [CreateComponentPlacedResourceX1](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex1.md) to create texture resources.
For more information about the `D3D12XBOX_DCC_OPTIONS` structure, see [D3D12XBOX_DCC_OPTIONS](../structs/d3d12xbox_dcc_options.md).
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

