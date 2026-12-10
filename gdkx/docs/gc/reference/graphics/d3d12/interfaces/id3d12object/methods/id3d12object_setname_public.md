---
author: sdgmiller
title: "SetName"
description: "Associates a name with the device object. This name is for use in debug diagnostics and tools."
kindex: ID3D12Object::SetName
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12object-setname.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Object::SetName


Associates a name with the device object.
This name is for use in debug diagnostics and tools.


## Syntax

```cpp
HRESULT SetName(
    LPCWSTR Name
)
```

### Parameters
*Name [in]*  
Type: <b>LPCWSTR</b>

A <b>NULL</b>-terminated <b>UNICODE</b> string that contains the name to associate with the device object.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

This method takes UNICODE names.

Note that this is simply a convenience wrapper around [ID3D12Object::SetPrivateData](./id3d12object_setprivatedata_public.md) with **WKPDID_D3DDebugObjectNameW**.
Therefore names which are set with `SetName` can be retrieved with [ID3D12Object::GetPrivateData](./id3d12object_getprivatedata_public.md) with the same GUID.
Additionally, D3D12 supports narrow strings for names, using the **WKPDID_D3DDebugObjectName** GUID directly instead.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Direct3D 12 Programming Environment Setup](https://learn.microsoft.com/windows/desktop/direct3d12/directx-12-programming-environment-set-up)



[ID3D12Object](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Object/id3d12object.md)


