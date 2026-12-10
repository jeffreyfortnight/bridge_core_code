---
author: sdgmiller
title: "D3D12_COMMAND_LIST_SUPPORT_FLAGS"
description: "Used to determine which kinds of command lists are capable of supporting various operations."
kindex: D3D12_COMMAND_LIST_SUPPORT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_command_list_support_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COMMAND_LIST_SUPPORT_FLAGS


Used to determine which kinds of command lists are capable of supporting various operations. For example, whether a command list supports immediate writes.



## Syntax

```cpp
typedef enum D3D12_COMMAND_LIST_SUPPORT_FLAGS
{
    D3D12_COMMAND_LIST_SUPPORT_FLAG_NONE = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_DIRECT = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_BUNDLE = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_COMPUTE = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_COPY = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_VIDEO_DECODE = 0,
    D3D12_COMMAND_LIST_SUPPORT_FLAG_VIDEO_PROCESS = 0
} D3D12_COMMAND_LIST_SUPPORT_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_NONE | Specifies that no command list supports the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_DIRECT | Specifies that direct command lists can support the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_BUNDLE | Specifies that command list bundles can support the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_COMPUTE | Specifies that compute command lists can support the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_COPY | Specifies that copy command lists can support the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_VIDEO_DECODE | Specifies that video-decode command lists can support the operation in question.  |
| D3D12_COMMAND_LIST_SUPPORT_FLAG_VIDEO_PROCESS | Specifies that video-processing command lists can support the operation is question.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[D3D12_COMMAND_LIST_TYPE.](../../d3d12_x/enums/d3d12_command_list_type.md)
