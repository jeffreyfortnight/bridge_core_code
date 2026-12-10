---
author: sdgmiller
title: "XG_SAMPLE_DESC (Xbox One family)"
description: "Describes multi-sampling parameters for a resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_SAMPLE_DESC
kindex: XG_SAMPLE_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_SAMPLE_DESC structure (Xbox One family)  
  
Describes multi-sampling parameters for a resource.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_SAMPLE_DESC {  
    UINT Count;
    UINT Quality;
} XG_SAMPLE_DESC  
```
  
<a id="membersSection"></a>
  
### Members
  
*Count*  
Type: UINT  
  
The number of multisamples per pixel.  
  
*Quality*  
Type: UINT  
  
The image quality level.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure describes multi-sampling parameters for a resource in the Xbox Graphics (XG) library. It is equivalent to the [DXGI_SAMPLE_DESC](https://learn.microsoft.com/windows/win32/api/dxgicommon/ns-dxgicommon-dxgi_sample_desc) structure in the [DXGI](https://learn.microsoft.com/windows/win32/api/_direct3ddxgi/) library.  
  
`XG_SAMPLE_DESC` is used by the following XG library structures:  
  
* [XG_RESOURCE_DESC](./xg_resource_desc.md)  
* [XG_TEXTURE2D_DESC](./xg_texture2d_desc.md)  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


