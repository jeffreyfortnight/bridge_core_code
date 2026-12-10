---
author: sdgmiller
title: "D3D12_WRITEBUFFERIMMEDIATE_PARAMETER"
description: "Specifies the immediate value and destination address written using ID3D12CommandList2::WriteBufferImmediate."
kindex: D3D12_WRITEBUFFERIMMEDIATE_PARAMETER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 144f0b897f80533189bd62aeb15e61f019a12e58
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_writebufferimmediate_parameter.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_WRITEBUFFERIMMEDIATE_PARAMETER


Specifies the immediate value and destination address written using [ID3D12GraphicsCommandList2::WriteBufferImmediate](../interfaces/id3d12graphicscommandlist2/methods/id3d12graphicscommandlist2_writebufferimmediate_public.md).



## Syntax

```cpp
typedef struct D3D12_WRITEBUFFERIMMEDIATE_PARAMETER
{
    D3D12_GPU_VIRTUAL_ADDRESS Dest;
    UINT32 Value;
} D3D12_WRITEBUFFERIMMEDIATE_PARAMETER
```

### Members
*Dest*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The GPU virtual address at which to write the value. The address must be aligned to a 32-bit (4-byte) boundary.


*Value*  
Type: UINT32

The 32-bit value to write.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
