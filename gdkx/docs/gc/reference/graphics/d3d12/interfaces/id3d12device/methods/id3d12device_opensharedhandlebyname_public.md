---
author: sdgmiller
title: "OpenSharedHandleByName"
description: "Opens a handle for shared resources, shared heaps, and shared fences, by using Name and Access."
kindex: ID3D12Device::OpenSharedHandleByName
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-opensharedhandlebyname.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::OpenSharedHandleByName


Opens a handle for shared resources, shared heaps, and shared fences, by using Name and Access.


## Syntax

```cpp
HRESULT OpenSharedHandleByName(
    LPCWSTR Name,
    DWORD Access,
    HANDLE  pNTHandle
)
```

### Parameters
*Name [in]*  
Type: LPCWSTR

The name that was optionally passed as the <i>Name</i> parameter in the call to
[ID3D12Device::CreateSharedHandle](./id3d12device_createsharedhandle_public.md).


*Access*  
Type: DWORD

The access level that was specified in the <i>Access</i> parameter in the call to
[ID3D12Device::CreateSharedHandle](./id3d12device_createsharedhandle_public.md).


*pNTHandle [out]*  
Type: HANDLE *

Pointer to the shared handle.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


