---
author: sdgmiller
title: "SetPrivateDataInterface"
description: "Associates an IUnknown-derived interface with the device object and associates that interface with an application-defined GUID."
kindex: ID3D12Object::SetPrivateDataInterface
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12object-setprivatedatainterface.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Object::SetPrivateDataInterface


Associates an [IUnknown](https://learn.microsoft.com/windows/desktop/api/unknwn/nn-unknwn-iunknown)-derived interface with the device object and associates that interface with an application-defined <b>GUID</b>.


## Syntax

```cpp
HRESULT SetPrivateDataInterface(
    const GUID & guid,
    const IUnknown  pData
)
```

### Parameters
*guid [in]*  
Type: const GUID &

The <b>GUID</b> to associate with the interface.


*pData [in, optional]*  
Type: const IUnknown *

A pointer to the [IUnknown](https://learn.microsoft.com/windows/desktop/api/unknwn/nn-unknwn-iunknown)-derived interface to be associated with the device object.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Object](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Object/id3d12object.md)

