---
author: sdgmiller
title: "D3D12_STREAM_OUTPUT_BUFFER_VIEW"
description: "Describes a stream output buffer."
kindex: D3D12_STREAM_OUTPUT_BUFFER_VIEW
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_stream_output_buffer_view.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STREAM_OUTPUT_BUFFER_VIEW


Describes a stream output buffer.



## Syntax

```cpp
typedef struct D3D12_STREAM_OUTPUT_BUFFER_VIEW
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT64 SizeInBytes;
    D3D12_GPU_VIRTUAL_ADDRESS BufferFilledSizeLocation;
} D3D12_STREAM_OUTPUT_BUFFER_VIEW
```

### Members
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

A D3D12_GPU_VIRTUAL_ADDRESS (a UINT64) that points to the stream output buffer.
If <b>SizeInBytes</b> is 0, this member isn't used and can be any value.


*SizeInBytes*  
Type: UINT64

The size of the stream output buffer in bytes.


*BufferFilledSizeLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The location of the value of how much data has been filled into the buffer, as a D3D12_GPU_VIRTUAL_ADDRESS (a UINT64).
This member can't be NULL; a filled size location must be supplied (which the hardware will increment as data is output).
If <b>SizeInBytes</b> is 0, this member isn't used and can be any value.


## Remarks

Use this structure with [SOSetTargets](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_sosettargets_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
