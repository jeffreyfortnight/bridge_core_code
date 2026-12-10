---
author: sdgmiller
title: "WriteBufferImmediate"
description: "Writes a number of 32-bit immediate values to the specified buffer locations directly from the command stream. (ID3D12GraphicsCommandList2.WriteBufferImmediate)"
kindex: ID3D12GraphicsCommandList2::WriteBufferImmediate
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist2-writebufferimmediate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList2::WriteBufferImmediate


Writes a number of 32-bit immediate values to the specified buffer locations directly from the command stream.


## Syntax

```cpp
void WriteBufferImmediate(
    UINT Count,
    const D3D12_WRITEBUFFERIMMEDIATE_PARAMETER  pParams,
    const D3D12_WRITEBUFFERIMMEDIATE_MODE  pModes
)
```

### Parameters
*Count*  
Type: UINT

The number of [D3D12_WRITEBUFFERIMMEDIATE_PARAMETER](../../../structs/d3d12_writebufferimmediate_parameter_public.md) structures that are pointed to by <i>pParams</i> and <i>pModes</i>.


*pParams [in]*  
Type: const D3D12_WRITEBUFFERIMMEDIATE_PARAMETER *

The address of an array containing a number of [D3D12_WRITEBUFFERIMMEDIATE_PARAMETER](../../../structs/d3d12_writebufferimmediate_parameter_public.md) structures equal to <i>Count</i>.


*pModes [in, optional]*  
Type: const D3D12_WRITEBUFFERIMMEDIATE_MODE *

The address of an array containing a number of  [D3D12_WRITEBUFFERIMMEDIATE_MODE](../../../enums/d3d12_writebufferimmediate_mode_public.md) structures equal to <i>Count</i>. The default value is <b>null</b>; passing <b>null</b> causes the system to write all immediate values using <b>D3D12_WRITEBUFFERIMMEDIATE_MODE_DEFAULT</b>.


### Return value
Type: void

None.

## Remarks

<b>WriteBufferImmediate</b> performs <i>Count</i> number of 32-bit writes: one for each value and destination specified in <i>pParams</i>.

The receiving buffer (resource) must be in the <b>D3D12_RESOURCE_STATE_COPY_DEST</b> state to be a valid destination for <b>WriteBufferImmediate</b>.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList2](../gc\reference\graphics\d3d12_x\interfaces\ID3D12GraphicsCommandList2/id3d12graphicscommandlist2.md)

