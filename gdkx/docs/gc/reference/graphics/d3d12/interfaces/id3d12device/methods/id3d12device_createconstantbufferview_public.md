---
author: sdgmiller
title: "CreateConstantBufferView"
description: "Creates a constant-buffer view for accessing resource data."
kindex: ID3D12Device::CreateConstantBufferView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createconstantbufferview.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateConstantBufferView


Creates a constant-buffer view for accessing resource data.


## Syntax

```cpp
void CreateConstantBufferView(
    const D3D12_CONSTANT_BUFFER_VIEW_DESC  pDesc,
    D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor
)
```

### Parameters
*pDesc [in, optional]*  
Type: const D3D12_CONSTANT_BUFFER_VIEW_DESC *

A pointer to a [D3D12_CONSTANT_BUFFER_VIEW_DESC](../../../structs/d3d12_constant_buffer_view_desc_public.md) structure that describes the constant-buffer view.


*DestDescriptor [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

Describes the CPU descriptor handle that represents the start of the heap that holds the constant-buffer view.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

