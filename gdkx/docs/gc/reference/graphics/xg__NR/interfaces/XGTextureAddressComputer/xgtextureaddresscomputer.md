---
author: sdgmiller
title: "XGTextureAddressComputer (Interface contents) (Xbox One family)"
description: "Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element microtiling and macrotiling."
ms.assetid: T:Windows.Xbox.NativeReference.XGTextureAddressComputer
kindex: XGTextureAddressComputer class, about
ms.author: mattlee
ms.topic: conceptual
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer (Xbox One family)  
  
Holds a computed texture layout for a specified texture resource. Also holds the additional state that allows the user to perform texture element microtiling and macrotiling.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
class XGTextureAddressComputer  
```
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XGTextureAddressComputer::AddRef](./methods/xgtextureaddresscomputer_addref.md) | Increments the reference count and returns the new value. |  
| [XGTextureAddressComputer::CopyFromSubresource](./methods/xgtextureaddresscomputer_copyfromsubresource.md) | Copies the 2D or 3D data from the specified subresource (mip + slice) of the resource to a linear destination. |  
| [XGTextureAddressComputer::CopyIntoSubresource](./methods/xgtextureaddresscomputer_copyintosubresource.md) | Copies the 2D or 3D linear input data into the specified subresource (mip + slice) of the resource by using **pTiledResourceBaseAddress** as the resource's base address. |  
| [XGTextureAddressComputer::GetMipLevelOffsetBytes](./methods/xgtextureaddresscomputer_getmipleveloffsetbytes.md) | Computes the offset (in bytes) of the specified mip level on the specified plane, from the base address of the resource. |  
| [XGTextureAddressComputer::GetResourceBaseAlignmentBytes](./methods/xgtextureaddresscomputer_getresourcebasealignmentbytes.md) | Gets the base alignment of the resource, in bytes. |  
| [XGTextureAddressComputer::GetResourceLayout](./methods/xgtextureaddresscomputer_getresourcelayout.md) | Returns the value of XG_RESOURCE_LAYOUT computed for this texture resource. |  
| [XGTextureAddressComputer::GetResourceSizeBytes](./methods/xgtextureaddresscomputer_getresourcesizebytes.md) | Gets the resource size, in bytes. |  
| [XGTextureAddressComputer::GetResourceSizePages](./methods/xgtextureaddresscomputer_getresourcesizepages.md) | Gets the resource size as the number of pages. |  
| [XGTextureAddressComputer::GetResourceTiling](./methods/xgtextureaddresscomputer_getresourcetiling.md) | Returns the resource tiling layout if the resource is created as a tiled resource by using the XG_RESOURCE_MISC_TILED flag. |  
| [XGTextureAddressComputer::GetTexelCoordinate](./methods/xgtextureaddresscomputer_gettexelcoordinate.md) | Computes the texel element coordinate of the specified offset to the base address of the resource. |  
| [XGTextureAddressComputer::GetTexelElementOffsetBytes](./methods/xgtextureaddresscomputer_gettexelelementoffsetbytes.md) | Computes the offset (in bytes) of the specified texel element, from the base address of the resource. |  
| [XGTextureAddressComputer::GetTextureViewDescriptor](./methods/xgtextureaddresscomputer_gettextureviewdescriptor.md) | Returns the texture view descriptor for the specified plane. |  
| [XGTextureAddressComputer::Release](./methods/xgtextureaddresscomputer_release.md) | Decrements the reference count and returns the new value. If the new value is zero, the object is deleted. |  

  
<a id="remarks"></a>
  
## Remarks  
  
The class is reference-counted and will delete itself when its reference count reaches zero.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


