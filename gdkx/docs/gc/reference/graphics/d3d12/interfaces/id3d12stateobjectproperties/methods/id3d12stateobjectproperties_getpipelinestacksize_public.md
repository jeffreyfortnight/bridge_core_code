---
author: sdgmiller
title: "GetPipelineStackSize (Xbox Series consoles)"
description: "Gets the current pipeline stack size."
kindex: ID3D12StateObjectProperties::GetPipelineStackSize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12stateobjectproperties-getpipelinestacksize.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12StateObjectProperties::GetPipelineStackSize (Xbox Series consoles)  


Gets the current pipeline stack size.




## Syntax

```cpp
UINT64 GetPipelineStackSize(
)
```

### Parameters
### Return value
Type: UINT64

The current pipeline stack size in bytes. When called on non-executable state objects, such as collections, the return value is 0.


## Remarks

This method and [SetPipelineStackSize](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md) are not re-entrant.  This means if calling either or both from separate threads, the app must synchronize on its own.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12StateObjectProperties](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObjectProperties/id3d12stateobjectproperties.md)


