---
author: sdgmiller
title: "XGComputeBufferLayout (Xbox One family)"
description: "Computes the hardware alignment for a buffer."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeBufferLayout(XG_BUFFER_DESC,XG_RESOURCE_LAYOUT@)
kindex: XGComputeBufferLayout
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeBufferLayout (Xbox One family)  
  
Computes the hardware alignment for a buffer.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGComputeBufferLayout(
         const XG_BUFFER_DESC* pDesc,  
         XG_RESOURCE_LAYOUT* pLayout  
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_BUFFER_DESC*](../structs/xg_buffer_desc.md)  

A description of the buffer resource, as a pointer to an [XG_BUFFER_DESC](../structs/xg_buffer_desc.md) structure.  
  
*pLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_RESOURCE_LAYOUT*](../structs/xg_resource_layout.md)  

A resource layout as a pointer to an [XG_RESOURCE_LAYOUT](../structs/xg_resource_layout.md) structure.  
  
<a id="ID4E3"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). If the function fails because *pDesc* and *pLayout* are null, the return code is set to **E_INVALIDARG**.  
  
This function returns E_INVALIDARG if *pDesc* and *pLayout* are null. Unlike any compute texture layout functions, such as [XGComputeTexture1DLayout](./xgcomputetexture1dlayout.md), this function has no other restrictions.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


