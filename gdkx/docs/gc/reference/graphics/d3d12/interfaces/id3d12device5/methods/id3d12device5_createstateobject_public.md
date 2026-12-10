---
author: sdgmiller
title: "CreateStateObject (Xbox Series consoles)"
description: "Creates an ID3D12StateObject."
kindex: ID3D12Device5::CreateStateObject
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 6c0e2729286e628893f23284544fccb1bdc07e12
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-createstateobject.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::CreateStateObject (Xbox Series consoles)  


Creates an [ID3D12StateObject](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md).


## Syntax

```cpp
HRESULT CreateStateObject(
    const D3D12_STATE_OBJECT_DESC  pDesc,
    const IID & riid,
    void  ppStateObject
)
```

### Parameters
*pDesc [in]*  
Type: const D3D12_STATE_OBJECT_DESC *

The description of the state object to create.


*riid*  
Type: const IID &

The GUID of the interface to create. Use <i>__uuidof(ID3D12StateObject)</i>.


*ppStateObject [out]*  
Type: void **

The returned state object.


### Return value
Type: HRESULT

Returns S_OK if successful; otherwise, returns one of the following values:

<ul>
<li>E_INVALIDARG if one of the input parameters is invalid.</li>
<li>E_OUTOFMEMORY if sufficient memory is not available to create the handle.</li>
<li>Possibly other error codes that are described in the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) topic.
</li>
</ul>


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


