---
author: sdgmiller
title: "GetType"
description: "Gets the type of the command list, such as direct, bundle, compute, or copy."
kindex: ID3D12CommandList::GetType
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12commandlist-gettype.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandList::GetType


Gets the type of the command list, such as direct, bundle, compute, or copy.




## Syntax

```cpp
D3D12_COMMAND_LIST_TYPE GetType(
)
```

### Parameters
### Return value
Type: D3D12_COMMAND_LIST_TYPE

This method returns the type of the command list,
as a [D3D12_COMMAND_LIST_TYPE](../gc\reference\graphics\d3d12_x\enums/d3d12_command_list_type.md) enumeration constant,
such as direct, bundle, compute, or copy.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12CommandList](../gc\reference\graphics\d3d12\interfaces\id3d12commandlist/id3d12commandlist_public.md)

