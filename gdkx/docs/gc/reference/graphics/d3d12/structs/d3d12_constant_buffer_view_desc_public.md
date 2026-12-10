---
author: sdgmiller
title: "D3D12_CONSTANT_BUFFER_VIEW_DESC"
description: "Describes a constant buffer to view."
kindex: D3D12_CONSTANT_BUFFER_VIEW_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_constant_buffer_view_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CONSTANT_BUFFER_VIEW_DESC


Describes a constant buffer to view.



## Syntax

```cpp
typedef struct D3D12_CONSTANT_BUFFER_VIEW_DESC
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT SizeInBytes;
} D3D12_CONSTANT_BUFFER_VIEW_DESC
```

### Members
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The D3D12_GPU_VIRTUAL_ADDRESS of the constant buffer.
D3D12_GPU_VIRTUAL_ADDRESS is a typedef'd alias of UINT64.


*SizeInBytes*  
Type: UINT

The size in bytes of the constant buffer.


## Remarks

This structure is used by [CreateConstantBufferView](../interfaces/id3d12device/methods/id3d12device_createconstantbufferview_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
