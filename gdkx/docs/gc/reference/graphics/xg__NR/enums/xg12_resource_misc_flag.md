---
author: sdgmiller
title: "XG12_RESOURCE_MISC_FLAG (Xbox One family)"
description: "Identifies options for resources."
ms.assetid: T:Windows.Xbox.NativeReference.XG12_RESOURCE_MISC_FLAG
kindex: XG12_RESOURCE_MISC_FLAG enumeration
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG12_RESOURCE_MISC_FLAG (Xbox One family)  
  
Identifies options for resources created with a D3D12-style resource description structure. 
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
typedef enum XG12_RESOURCE_MISC_FLAG
{
    XG12_RESOURCE_MISC_NONE = 0,
    XG12_RESOURCE_MISC_ALLOW_RENDER_TARGET = 0x1,
    XG12_RESOURCE_MISC_ALLOW_DEPTH_STENCIL = 0x2,
    XG12_RESOURCE_MISC_ALLOW_UNORDERED_ACCESS = 0x4,
    XG12_RESOURCE_MISC_DENY_SHADER_RESOURCE = 0x8,
    XG12_RESOURCE_MISC_ALLOW_SIMULTANEOUS_ACCESS = 0x20,
    XG12_RESOURCE_MISC_DENY_COMPRESSION_DATA = 0x300000,
    XG12_RESOURCE_MISC_FLAG_DENY_DEPTH_COMPRESSION_DATA = 0x100000,
    XG12_RESOURCE_MISC_FLAG_DENY_STENCIL_COMPRESSION_DATA = 0x200000,
    XG12_RESOURCE_MISC_ALLOW_DCC = 0x400000,
    XG12_RESOURCE_MISC_FORCE_TEXTURE_COMPATIBILITY = 0x800000,  
    XG12_RESOURCE_MISC_FLAG_DENY_DEPTH_STENCIL_HTILE = 0x80000000,
} XG12_RESOURCE_MISC_FLAG  
```
  
<a id="ID4E2B"></a>
  
## Constants  
  
| Constant| Description| 
| --- | --- | 
| XG12_RESOURCE_MISC_NONE| No options are specified. | 
| XG12_RESOURCE_MISC_ALLOW_RENDER_TARGET| Allows the resource to be a render target. | 
| XG12_RESOURCE_MISC_ALLOW_DEPTH_STENCIL| Allows the resource to be used for depth and stencil data. | 
| XG12_RESOURCE_MISC_ALLOW_UNORDERED_ACCESS| Allows the resource to be used with unordered access. | 
| XG12_RESOURCE_MISC_DENY_SHADER_RESOURCE| Doesn't allow the resource to be a shader resource. | 
| XG12_RESOURCE_MISC_ALLOW_SIMULTANEOUS_ACCESS| Allows the resource to be simultaneously accessed by multiple different queues, devices, or processes. The resource can be simultaneously accessed by multiple readers and one writer, as long as the writer doesn't concurrently modify texels that a reader is accessing. | 
| XG12_RESOURCE_MISC_DENY_COMPRESSION_DATA| Denies the resource the ability to use compression metadata of all types. This flag prevents the creation of CMask and FMask metadata surfaces for render target resources. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources.  | 
| XG12_RESOURCE_MISC_FLAG_DENY_DEPTH_COMPRESSION_DATA| Denies the resource the ability to use depth compression metadata. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources.  | 
| XG12_RESOURCE_MISC_FLAG_DENY_STENCIL_COMPRESSION_DATA| Denies the resource the ability to use stencil compression metadata. This flag does not prevent the creation of the HTile metadata surface for depth stencil resources.  | 
| XG12_RESOURCE_MISC_ALLOW_DCC| Allows Delta Color Compression (DCC). When DCC is used with a render target resource, CMask is not used. This flag overrides XG12_RESOURCE_MISC_DENY_COMPRESSION_DATA. | 
| XG12_RESOURCE_MISC_FORCE_TEXTURE_COMPATIBILITY| Force delta color&ndash;compressed resources to maintain compatibility with texture sampling. | 
| XG12_RESOURCE_MISC_FLAG_DENY_DEPTH_STENCIL_HTILE | Prevents the creation of an HTile metadata surface with a depth stencil resource. |
  
<a id="remarks"></a>
  
## Remarks  
  
This enumeration is used by the **MiscFlags** member of the [XG_RESOURCE_DESC](../structs/xg_resource_desc.md) structure.  
  
This enumeration is equivalent to the D3D12_RESOURCE_FLAGS enumeration. The Xbox version of the [D3D12_RESOURCE_FLAGS](../../d3d12_x/enums/d3d12_resource_flags.md) enumeration adds Xbox extension members to the PC version of the [D3D12_RESOURCE_FLAGS](https://msdn.microsoft.com/library/dn986742(v=vs.85).aspx) enumeration.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

