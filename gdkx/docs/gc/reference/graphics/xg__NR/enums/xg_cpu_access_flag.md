---
author: sdgmiller
title: "XG_CPU_ACCESS_FLAG (Xbox One family)"
description: "Specifies the types of CPU access allowed for a resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_CPU_ACCESS_FLAG
kindex: XG_CPU_ACCESS_FLAG enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/03/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_CPU_ACCESS_FLAG (Xbox One family)  
  
Specifies the types of CPU access allowed for a resource.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_CPU_ACCESS_FLAG
{
    XG_CPU_ACCESS_WRITE = 0x10000L,
    XG_CPU_ACCESS_READ = 0x20000L
}  
```
  
<a id="ID4EOB"></a>
  
## Constants  
  
| Constant| Description| 
| --- | --- | 
| XG_CPU_ACCESS_WRITE| The resource is to be mappable, to enable the CPU to change its contents. Resources created with this flag cannot be set as outputs of the pipeline, and they must be created with either dynamic or staging usage (see [XG_USAGE](./xg_usage.md)). | 
| XG_CPU_ACCESS_READ| The resource is to be mappable, to enable the CPU to read its contents. Resources created with this flag cannot be set as either inputs or outputs to the pipeline, and they must be created with staging usage (see [XG_USAGE](./xg_usage.md)). | 
  
<a id="remarks"></a>
  
## Remarks  
  
This enumeration is used in [XG_BUFFER_DESC](../structs/xg_buffer_desc.md), [XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md), [XG_TEXTURE2D_DESC](../structs/xg_texture2d_desc.md), and [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md).   
  
Applications may combine one or more of these flags with a logical OR. When possible, create resources with no CPU access flags, because this enables better optimization of resources.   
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


