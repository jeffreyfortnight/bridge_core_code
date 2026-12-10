---
author: sdgmiller
title: "XGCreateTextureComputerWithPitch (Xbox One family)"
description: "Creates a texture address computer object for a Direct3D12-style resource description."
ms.assetid: M:Windows.Xbox.NativeReference.XGCreateTextureComputerWithPitch(XG_RESOURCE_DESC,UINT,XGTextureAddressComputer@)
kindex: XGCreateTextureComputerWithPitch
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGCreateTextureComputerWithPitch (Xbox One family)  
  
Creates a texture address computer object for a Direct3D12-style resource description.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGCreateTextureComputerWithPitch(
         const XG_RESOURCE_DESC *pDesc,
         UINT Pitch,
         XGTextureAddressComputer **ppComputer
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DESC*](../structs/xg_resource_desc.md)  

Describes the resource.  
  
*Pitch* &nbsp;&nbsp;\_In\_  
Type: UINT  

The pitch, in texels.  
  
*ppComputer* &nbsp;&nbsp;\_Out\_  
Type: XGTextureAddressComputer**  

On success, contains the address of an XGTextureAddressComputer configured for the passed-in resource and pitch.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). If the function fails because *pDesc* describes a buffer, the return value is set to **E_INVALIDARG**.  
  
<a id="remarks"></a>
  
## Remarks  
  
Buffers are not supported.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

