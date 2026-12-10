---
author: sdgmiller
title: "D3D12_STREAM_OUTPUT_DESC"
description: "Describes a streaming output buffer."
kindex: D3D12_STREAM_OUTPUT_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_stream_output_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STREAM_OUTPUT_DESC


Describes a streaming output buffer.



## Syntax

```cpp
typedef struct D3D12_STREAM_OUTPUT_DESC
{
    const D3D12_SO_DECLARATION_ENTRY  pSODeclaration;
    UINT NumEntries;
    const UINT  pBufferStrides;
    UINT NumStrides;
    UINT RasterizedStream;
} D3D12_STREAM_OUTPUT_DESC
```

### Members
*pSODeclaration*  
Type: const D3D12_SO_DECLARATION_ENTRY *

An array of [D3D12_SO_DECLARATION_ENTRY](./d3d12_so_declaration_entry_public.md) structures. Can't be <b>NULL</b> if <b>NumEntries</b> &gt; 0.


*NumEntries*  
Type: UINT

The number of entries in the stream output declaration array that the <b>pSODeclaration</b> member points to.


*pBufferStrides*  
Type: const UINT *

An array of buffer strides; each stride is the size of an element for that buffer.


*NumStrides*  
Type: UINT

The number of strides (or buffers) that the <b>pBufferStrides</b> member points to.


*RasterizedStream*  
Type: UINT

The index number of the stream to be sent to the rasterizer stage.


## Remarks

A [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) object contains a <b>D3D12_STREAM_OUTPUT_DESC</b> structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

