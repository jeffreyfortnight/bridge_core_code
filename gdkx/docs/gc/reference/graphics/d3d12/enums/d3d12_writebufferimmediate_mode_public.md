---
author: sdgmiller
title: "D3D12_WRITEBUFFERIMMEDIATE_MODE"
description: "Specifies the mode used by a WriteBufferImmediate operation."
kindex: D3D12_WRITEBUFFERIMMEDIATE_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_writebufferimmediate_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_WRITEBUFFERIMMEDIATE_MODE


Specifies the mode used by a <b>WriteBufferImmediate</b> operation.



## Syntax

```cpp
typedef enum D3D12_WRITEBUFFERIMMEDIATE_MODE
{
    D3D12_WRITEBUFFERIMMEDIATE_MODE_DEFAULT = 0,
    D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_IN = 1,
    D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_OUT = 2
} D3D12_WRITEBUFFERIMMEDIATE_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_WRITEBUFFERIMMEDIATE_MODE_DEFAULT | The write operation behaves the same as normal copy-write operations.  |
| D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_IN | The write operation is guaranteed to occur after all preceding commands in the command stream have started, including previous <b>WriteBufferImmediate</b> operations.  |
| D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_OUT | The write operation is deferred until all previous commands in the command stream have completed through the GPU pipeline, including previous <b>WriteBufferImmediate</b> operations. Write operations that specify <b>D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_OUT</b> don't block subsequent operations from starting. If there are no previous operations in the command stream, then the write operation behaves as if <b>D3D12_WRITEBUFFERIMMEDIATE_MODE_MARKER_IN</b> was specified.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[ID3D12GraphicsCommandList::WriteBufferImmediate](../../d3d12_x/interfaces/ID3D12GraphicsCommandList2/id3d12graphicscommandlist2.md)
