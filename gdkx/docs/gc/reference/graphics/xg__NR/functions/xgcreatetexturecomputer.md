---
author: sdgmiller
title: "XGCreateTextureComputer (Xbox One family)"
description: "Creates a texture address computer object for the specified D3D12-style resource description."
ms.assetid: M:Windows.Xbox.NativeReference.XGCreateTextureComputer(XG_RESOURCE_DESC,XGTextureAddressComputer@)
kindex: XGCreateTextureComputer
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGCreateTextureComputer (Xbox One family)  
  
Creates a texture address computer object for the specified D3D12-style resource description.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGCreateTextureComputer(
         const XG_RESOURCE_DESC *pDesc,
         XGTextureAddressComputer **ppComputer
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DESC*](../structs/xg_resource_desc.md)  

The resource description as a pointer to an XG_RESOURCE_DESC structure, which can describe a texture of any dimension.  
  
*ppComputer* &nbsp;&nbsp;\_Out\_  
Type: XGTextureAddressComputer**  

Outputs the computed texture layout for the specified texture resource, along with the additional state that allows the user to perform texture element microtiling and macrotiling, as a pointer to an [XGTextureAddressComputer](../interfaces/XGTextureAddressComputer/xgtextureaddresscomputer.md) instance.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). If the function fails because *pDesc* describes a buffer, the return value is set to **E_INVALIDARG**.  
  
<a id="remarks"></a>
  
## Remarks  
  
Buffer descriptions are not supported and will return E_INVALIDARG.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

