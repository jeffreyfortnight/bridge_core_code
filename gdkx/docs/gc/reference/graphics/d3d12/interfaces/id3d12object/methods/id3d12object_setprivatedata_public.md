---
author: sdgmiller
title: "SetPrivateData"
description: "Sets application-defined data to a device object and associates that data with an application-defined GUID."
kindex: ID3D12Object::SetPrivateData
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12object-setprivatedata.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Object::SetPrivateData


Sets application-defined data to a device object and associates that data with an application-defined <b>GUID</b>.


## Syntax

```cpp
HRESULT SetPrivateData(
    const GUID & guid,
    UINT DataSize,
    const void  pData
)
```

### Parameters
*guid [in]*  
Type: const GUID &

The <b>GUID</b> to associate with the data.


*DataSize [in]*  
Type: UINT

The size in bytes of the data.


*pData [in, optional]*  
Type: const void *

A pointer to a memory block that contains the data to be stored with this device object. If <i>pData</i> is <b>NULL</b>, <i>DataSize</i> must also be 0, and any data that was previously associated with the <b>GUID</b> specified in <i>guid</i> will be destroyed.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

Rather than using the Direct3D 11 debug object naming scheme of calling <b>ID3D12Object::SetPrivateData</b> using <b>WKPDID_D3DDebugObjectName</b> with an ASCII name,
call [ID3D12Object::SetName](./id3d12object_setname_public.md) with a UNICODE name.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Object](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Object/id3d12object.md)


