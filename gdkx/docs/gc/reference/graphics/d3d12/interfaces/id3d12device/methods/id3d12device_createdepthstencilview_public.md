---
author: sdgmiller
title: "CreateDepthStencilView"
description: "Creates a depth-stencil view for accessing resource data."
kindex: ID3D12Device::CreateDepthStencilView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createdepthstencilview.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateDepthStencilView


Creates a depth-stencil view for accessing resource data.


## Syntax

```cpp
void CreateDepthStencilView(
    ID3D12Resource  pResource,
    const D3D12_DEPTH_STENCIL_VIEW_DESC  pDesc,
    D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor
)
```

### Parameters
*pResource [in, optional]*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) object that represents the depth stencil.


At least one of <i>pResource</i> or <i>pDesc</i>  must be provided.
A null <i>pResource</i> is used to initialize a null descriptor, which guarantees D3D11-like null binding behavior (reading 0s, writes are discarded), but must have a valid <i>pDesc</i> in order to determine the descriptor type.


*pDesc [in, optional]*  
Type: const D3D12_DEPTH_STENCIL_VIEW_DESC *

A pointer to a [D3D12_DEPTH_STENCIL_VIEW_DESC](../../../structs/d3d12_depth_stencil_view_desc_public.md) structure that describes the depth-stencil view.


A null <i>pDesc</i> is used to initialize a default descriptor, if possible. This behavior is identical to the D3D11 null descriptor behavior, where defaults are filled in. This behavior inherits the resource format and dimension (if not typeless) and DSVs target the  first mip and all array slices. Not all resources support null descriptor initialization.


*DestDescriptor [in]*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

Describes the CPU descriptor handle that represents the start of the heap that holds the depth-stencil view.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

