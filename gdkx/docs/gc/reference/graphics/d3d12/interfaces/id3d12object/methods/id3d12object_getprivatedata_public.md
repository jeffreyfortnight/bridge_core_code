---
author: sdgmiller
title: "GetPrivateData"
description: "Gets application-defined data from a device object."
kindex: ID3D12Object::GetPrivateData
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 440f82c8b46d7c5974f49bf7c0b7c2384c82db97
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12object-getprivatedata.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Object::GetPrivateData


Gets application-defined data from a device object.


## Syntax

```cpp
HRESULT GetPrivateData(
    const GUID & guid,
    UINT  pDataSize,
    void  pData
)
```

### Parameters
*guid [in]*  
Type: const GUID &

The <b>GUID</b> that is associated with the data.


*pDataSize [in, out]*  
Type: UINT *

A pointer to a variable that on input contains the size, in bytes, of the buffer that <i>pData</i> points to, and on output contains the size, in bytes, of the amount of data that <b>GetPrivateData</b> retrieved.


*pData [out, optional]*  
Type: void *

A pointer to a memory block that receives the data from the device object if <i>pDataSize</i> points to a value that specifies a buffer large enough to hold the data.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

If the data returned is a pointer to an [IUnknown](https://learn.microsoft.com/windows/desktop/api/unknwn/nn-unknwn-iunknown), or one of its derivative classes, which was previously set by SetPrivateDataInterface, that interface will have its reference count incremented before the private data is returned.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Object](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Object/id3d12object.md)

