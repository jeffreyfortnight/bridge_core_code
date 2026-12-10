---
author: sdgmiller
title: "D3D12_STATE_OBJECT_DESC"
description: "Description of a state object. Pass this structure into ID3D12Device::CreateStateObject."
kindex: D3D12_STATE_OBJECT_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_state_object_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATE_OBJECT_DESC


Description of a state object. Pass a value of this structure type to [ID3D12Device5::CreateStateObject](../interfaces/id3d12device5/methods/id3d12device5_createstateobject_public.md).



## Syntax

```cpp
typedef struct D3D12_STATE_OBJECT_DESC
{
    D3D12_STATE_OBJECT_TYPE Type;
    UINT NumSubobjects;
    const D3D12_STATE_SUBOBJECT  pSubobjects;
} D3D12_STATE_OBJECT_DESC
```

### Members
*Type*  
Type: D3D12_STATE_OBJECT_TYPE

The type of the state object.


*NumSubobjects*  
Type: UINT

Size of the <i>pSubobjects</i> array.


*pSubobjects*  
Type: const D3D12_STATE_SUBOBJECT *

An array of subobject definitions.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
