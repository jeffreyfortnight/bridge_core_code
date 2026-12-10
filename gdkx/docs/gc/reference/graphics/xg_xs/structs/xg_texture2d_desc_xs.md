---
author: sdgmiller
title: "XG_TEXTURE2D_DESC (Xbox Series consoles)"
description: "Describes a 2D texture for the XG texture layout APIs."
kindex: XG_TEXTURE2D_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TEXTURE2D_DESC (Xbox Series consoles)  

Describes a 2D texture for the XG texture layout APIs, in a Direct3D 11-style structure.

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
    XG_SWIZZLE_MODE SwizzleMode;  
    UINT Pitch;  
} XG_TEXTURE2D_DESC  
```
  
### Members  
  
*Width*  
Type: UINT  
  
Width in texels.
  
*Height*  
Type: UINT  
  
Height in texels.
  
*MipLevels*  
Type: UINT  
  
Number of mip levels.
  
*ArraySize*  
Type: UINT  
  
Array size.
  
*Format*  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The resource data format as a pointer to an [XG_FORMAT](../../xg__NR/enums/xg_format.md) enumeration. 
  
*SampleDesc*  
Type: [XG_SAMPLE_DESC](../../xg__NR/structs/xg_sample_desc.md)  
  
The sample's description as an [XG_SAMPLE_DESC](../../xg__NR/structs/xg_sample_desc.md) structure. 
  
*Usage*  
Type: [XG_USAGE](../../xg__NR/enums/xg_usage.md)  
  
The usage as an [XG_USAGE](../../xg__NR/enums/xg_usage.md) enumeration constant. 
  
*BindFlags*  
Type: UINT  
  
Flags that identify how the buffer will be bound to the pipeline. A logically OR'd combination of [XG_BIND_FLAG](../../xg__NR/enums/xg_bind_flag.md) enumeration constants.  
  
*CPUAccessFlags*  
Type: UINT  
  
CPU access flags, or 0 if no CPU access is necessary. A logically OR'd combination of [XG_CPU_ACCESS_FLAG](../../xg__NR/enums/xg_cpu_access_flag.md) enumeration constants.  
  
*MiscFlags*  
Type: UINT  
  
Miscellaneous flags, or 0 if unused. A logically OR'd combination of [XG_RESOURCE_MISC_FLAG](../../xg__NR/enums/xg_resource_misc_flag.md) enumeration constants. 
  
*SwizzleMode*  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The swizzle mode as a pointer to an [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md) enumeration. 
  
*Pitch*  
Type: UINT  
  
Unsupported; must pass 0 for this parameter. 
  
## Remarks  
  
This structure is used by the following API items:   
   
* [XGComputeTexture2DLayout](../../xg__NR/functions/xgcomputetexture2dlayout.md)  
* [XGCreateTexture2DComputer](../../xg__NR/functions/xgcreatetexture2dcomputer.md)  
  
## Requirements  
  
**Header:** xg_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

