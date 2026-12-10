---
author: sdgmiller
title: "SetResidencyPriority"
description: "This method sets residency priorities of a specified list of objects."
kindex: ID3D12Device1::SetResidencyPriority
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device1-setresidencypriority.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device1::SetResidencyPriority


This method sets residency priorities of a specified list of objects.


## Syntax

```cpp
HRESULT SetResidencyPriority(
    UINT NumObjects,
    ID3D12Pageable const  ppObjects,
    const D3D12_RESIDENCY_PRIORITY  pPriorities
)
```

### Parameters
*NumObjects*  
Type: UINT

Specifies the number of objects in the <i>ppObjects</i> and <i>pPriorities</i> arrays.


*ppObjects [in]*  
Type: ID3D12Pageable *const *

Specifies an array, of length <i>NumObjects</i>, containing references to [ID3D12Pageable](../../id3d12pageable/id3d12pageable_public.md) objects.


*pPriorities [in]*  
Type: const D3D12_RESIDENCY_PRIORITY *

Specifies an array, of length <i>NumObjects</i>, of [D3D12_RESIDENCY_PRIORITY](../../../enums/d3d12_residency_priority_public.md) values for the list of objects.


### Return value
Type: HRESULT

This method returns an HRESULT success or error code.


## Remarks

For more information, refer to [Residency](https://learn.microsoft.com/windows/desktop/direct3d12/residency).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device1](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


