---
author: sdgmiller
title: "Unmap"
description: "Invalidates the CPU pointer to the specified subresource in the resource."
kindex: ID3D12Resource::Unmap
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: b48b6df52173bf2237f5d4c22f073844e212ccdf
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12resource-unmap.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Resource::Unmap


Invalidates the CPU pointer to the specified subresource in the resource.


## Syntax

```cpp
void Unmap(
    UINT Subresource,
    const D3D12_RANGE  pWrittenRange
)
```

### Parameters
*Subresource*  
Type: UINT

Specifies the index of the subresource.


*pWrittenRange [in, optional]*  
Type: const D3D12_RANGE *

A pointer to a [D3D12_RANGE](../../../structs/d3d12_range_public.md) structure that describes the range of memory to unmap.

This indicates the region the CPU might have modified, and the coordinates are subresource-relative. A null pointer indicates the entire subresource might have been modified by the CPU. It is valid to specify the CPU didn't write any data by passing a range where <b>End</b> is less than or equal to <b>Begin</b>.

This parameter is only used by tooling, and not for correctness of the actual unmap operation.


### Return value
Type: void

None.

## Remarks

Refer to the extensive Remarks and Examples for the [Map](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)



[Map](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md)



[Subresources](https://learn.microsoft.com/windows/desktop/direct3d12/subresources)


