---
author: sdgmiller
title: "XG_RESOURCE_DESC (Xbox One family)"
description: "Describes an XG resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_RESOURCE_DESC
kindex: XG_RESOURCE_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_RESOURCE_DESC structure (Xbox One family)  
Describes an XG resource. 
<a id="syntaxSection"></a>

   

## Syntax  
```cpp
typedef struct XG_RESOURCE_DESC {
    XG_RESOURCE_DIMENSION Dimension;
    UINT64 Alignment;
    UINT64 Width;
    UINT Height;
    UINT16 DepthOrArraySize;
    UINT16 MipLevels;
    XG_FORMAT Format;
    XG_SAMPLE_DESC SampleDesc;
    XG_TEXTURE_LAYOUT Layout;
    XG12_RESOURCE_MISC_FLAG MiscFlags;
} XG_RESOURCE_DESC  
```

<a id="ID4EI"></a>

   

### Members  
  
*Dimension*  
Type: [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md)  

The resource's dimensionality as an [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md) enumeration constant. Currently, only texture dimensions are supported. 
  
  
*Alignment*  
Type: UINT64  

The resource's alignment, in bytes. For the default alignment, specify zero. 
  
  
*Width*  
Type: UINT64  

The resource's width, in texels. 
  
  
*Height*  
Type: UINT  

The resource's height, in texels. 
  
  
*DepthOrArraySize*  
Type: UINT16  

For volume textures, the depth of the resource. For array textures, the number of array slices. 
  
  
*MipLevels*  
Type: UINT16  

The number of mip levels in the resource. For a full mip chain, specify zero. 
  
  
*Format*  
Type: [XG_FORMAT](../enums/xg_format.md)  

The format as an [XG_FORMAT](../enums/xg_format.md) enumeration constant (equivalent to DXGI_FORMAT values). 
  
  
*SampleDesc*  
Type: [XG_SAMPLE_DESC](./xg_sample_desc.md)  

The sample's description as an [XG_SAMPLE_DESC](./xg_sample_desc.md) structure, which is equivalent to [DXGI_SAMPLE_DESC](https://learn.microsoft.com/windows/desktop/api/dxgicommon/ns-dxgicommon-dxgi_sample_desc). 
  
  
*Layout*  
Type: [XG_TEXTURE_LAYOUT](../enums/xg_texture_layout.md)  

The texture tiling mode as an [XG_TEXTURE_LAYOUT](../enums/xg_texture_layout.md) enumeration constant. To select the default tiling mode, specify XG_TEXTURE_LAYOUT_UNKNOWN. 
  
  
*MiscFlags*  
Type: [XG12_RESOURCE_MISC_FLAG](../enums/xg12_resource_misc_flag.md)  

Flags as a bitwise-OR'd combination of [XG12_RESOURCE_MISC_FLAG](../enums/xg12_resource_misc_flag.md) enumeration constants, such as for "none", "allow render target", "allow depth stencil", "allow unordered access", or "deny shader resource". XG12_RESOURCE_MISC_FLAG is equivalent to [D3D12_RESOURCE_FLAGS](../../d3d12_x/enums/d3d12_resource_flags.md).  



 
<a id="remarks"></a>

   

## Remarks  
   
  
This structure is used by the API item [XGCreateTextureComputer](../functions/xgcreatetexturecomputer.md).  

   
  
This structure is identical to [D3D12_RESOURCE_DESC](https://msdn.microsoft.com/library/dn903813(v=vs.85).aspx) and can describe a texture of any dimension to XG.  

Note that XG_RESOURCE_DESC is a subset of [D3D12XBOX_RESOURCE_DESC](../../d3d12_x/structs/d3d12xbox_resource_desc.md). 
The members of D3D12XBOX_RESOURCE_DESC that are not present in XG_RESOURCE_DESC, specifically the DCC options structure, do not have any impact on the computed memory layout specified by the resource desc.


   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xg.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[xg](../gc\reference\graphics\xg__NR/xg_members.md)  


