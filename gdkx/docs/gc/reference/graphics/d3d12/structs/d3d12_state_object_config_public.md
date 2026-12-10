---
author: sdgmiller
title: "D3D12_STATE_OBJECT_CONFIG"
description: "Defines general properties of a state object."
kindex: D3D12_STATE_OBJECT_CONFIG
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_state_object_config.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATE_OBJECT_CONFIG


Defines general properties of a state object.



## Syntax

```cpp
typedef struct D3D12_STATE_OBJECT_CONFIG
{
    D3D12_STATE_OBJECT_FLAGS Flags;
} D3D12_STATE_OBJECT_CONFIG
```

### Members
*Flags*  
Type: D3D12_STATE_OBJECT_FLAGS

A value from the [D3D12_STATE_OBJECT_FLAGS](../enums/d3d12_state_object_flags_public.md) flags enumeration that specifies the requirements for the state object.


## Remarks

The presence of this subobject in a state object is optional.  If present, all exports in the state object must be associated with the same subobject (or one with a matching definition).  This consistency requirement does not apply across existing collections that are included in a larger state object.
## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
