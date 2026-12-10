---
author: sdgmiller
title: "XG_TEXTURE2D_DESC (Xbox One family)"
description: "Describes a 2D texture for the XG texture layout APIs."
ms.assetid: T:Windows.Xbox.NativeReference.XG_TEXTURE2D_DESC
kindex: XG_TEXTURE2D_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TEXTURE2D_DESC structure (Xbox One family)  
  
Describes a 2D texture for the XG texture layout APIs.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_TEXTURE2D_DESC {  
    UINT Width;
    UINT Height;
    UINT MipLevels;
    UINT ArraySize;
    XG_FORMAT Format;
    XG_SAMPLE_DESC SampleDesc;
    XG_USAGE Usage;
    UINT BindFlags;
    UINT CPUAccessFlags;
    UINT MiscFlags;
    UINT ESRAMOffsetBytes;
    UINT ESRAMUsageBytes;
    XG_TILE_MODE TileMode;
    UINT Pitch;
} XG_TEXTURE2D_DESC  
```
  
<a id="membersSection"></a>
  
### Members
  
*Width*  
Type: UINT  
  
The texture width, in texels.  
  
*Height*  
Type: UINT  
  
The texture height, in texels.  
  
*MipLevels*  
Type: UINT  
  
The maximum number of mipmap levels in the texture.  
  
*ArraySize*  
Type: UINT  
  
The number of textures in the array.  
  
*Format*  
Type: [XG_FORMAT](../enums/xg_format.md)  
  
The resource data format, as an [XG_FORMAT](../enums/xg_format.md) enumeration constant.  
  
*SampleDesc*  
Type: [XG_SAMPLE_DESC](./xg_sample_desc.md)  
  
The sample's description, as an [XG_SAMPLE_DESC](./xg_sample_desc.md) structure.  
  
*Usage*  
Type: [XG_USAGE](../enums/xg_usage.md)  
  
The usage, as an [XG_USAGE](../enums/xg_usage.md) enumeration constant.  
  
*BindFlags*  
Type: UINT  
  
Flags that indicate how the buffer will be bound to the pipeline, as a bitwise OR combination of [XG_BIND_FLAG](../enums/xg_bind_flag.md) enumeration constants.  
  
*CPUAccessFlags*  
Type: UINT  
  
CPU access flags, as either a bitwise OR combination of [XG_CPU_ACCESS_FLAG](../enums/xg_cpu_access_flag.md) enumeration constants or 0 if no CPU access is necessary.
  
*MiscFlags*  
Type: UINT  
  
Miscellaneous flags, as either a bitwise OR combination of [XG_RESOURCE_MISC_FLAG](../enums/xg_resource_misc_flag.md) enumeration constants or 0 if unused.  
  
*ESRAMOffsetBytes*  
Type: UINT  
  
Reserved for internal use.  
  
*ESRAMUsageBytes*  
Type: UINT  
  
Reserved for internal use.  
  
*TileMode*  
Type: [XG_TILE_MODE](../enums/xg_tile_mode.md)  
  
The tile mode, as an [XG_TILE_MODE](../enums/xg_tile_mode.md) enumeration constant.  
  
*Pitch*  
Type: UINT  
  
The texture pitch.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure describes a 2D texture for the Xbox Graphics (XG) library. `XG_TEXTURE2D_DESC` is used by the following XG library functions:  
  
* [XGComputeTexture2DLayout](../functions/xgcomputetexture2dlayout.md)  
* [XGCreateTexture2DComputer](../functions/xgcreatetexture2dcomputer.md)  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


