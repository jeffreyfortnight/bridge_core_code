---
author: sdgmiller
title: "EnumerateMetaCommands (Xbox Series consoles)"
description: "Queries reflection metadata about available meta commands."
kindex: ID3D12Device5::EnumerateMetaCommands
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b35e195314350c27fcd0c24b3a71f2d9b9e458d3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device5-enumeratemetacommands.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device5::EnumerateMetaCommands (Xbox Series consoles)  


Queries reflection metadata about available meta commands.


## Syntax

```cpp
HRESULT EnumerateMetaCommands(
    UINT  pNumMetaCommands,
    D3D12_META_COMMAND_DESC  pDescs
)
```

### Parameters
*pNumMetaCommands*  
Type: UINT *

A pointer to a [UINT](https://learn.microsoft.com/windows/desktop/WinProg/windows-data-types) containing the number of meta commands to query for. This field determines the size of the <i>pDescs</i> array, unless <i>pDescs</i> is <b>nullptr</b>.


*pDescs*  
Type: D3D12_META_COMMAND_DESC *

An optional pointer to an array of [D3D12_META_COMMAND_DESC](../../../structs/d3d12_meta_command_desc_public.md) containing the descriptions of the available meta commands. Pass `nullptr` to have the number of available meta commands returned in <i>pNumMetaCommands</i>.


### Return value
Type: HRESULT

If this method succeeds, it returns <b>S_OK</b>. Otherwise, it returns an [HRESULT](https://learn.microsoft.com/windows/win32/com/structure-of-com-error-codes) error code.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12Device5](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


