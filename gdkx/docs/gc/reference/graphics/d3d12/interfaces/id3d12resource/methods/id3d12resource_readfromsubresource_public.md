---
author: sdgmiller
title: "ReadFromSubresource"
description: "Uses the CPU to copy data from a subresource, enabling the CPU to read the contents of most textures with undefined layouts."
kindex: ID3D12Resource::ReadFromSubresource
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12resource-readfromsubresource.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Resource::ReadFromSubresource


Uses the CPU to copy data from a subresource, enabling the CPU to read the contents of most textures with undefined layouts.


## Syntax

```cpp
HRESULT ReadFromSubresource(
    void  pDstData,
    UINT DstRowPitch,
    UINT DstDepthPitch,
    UINT SrcSubresource,
    const D3D12_BOX  pSrcBox
)
```

### Parameters
*pDstData [out]*  
Type: void *

A pointer to the destination data in memory.


*DstRowPitch*  
Type: UINT

The distance from one row of destination data to the next row.


*DstDepthPitch*  
Type: UINT

The distance from one depth slice of destination data to the next.


*SrcSubresource*  
Type: UINT

Specifies the index of the subresource to read from.


*pSrcBox [in, optional]*  
Type: const D3D12_BOX *

A pointer to a box that defines the portion of the destination subresource to copy the resource data from.
If NULL, the data is read from the destination subresource with no offset.
The dimensions of the destination must fit the destination (see
[D3D12_BOX](../../../structs/d3d12_box_public.md)).


An empty box results in a no-op.
A box is empty if the top value is greater than or equal to the bottom value, or the left value is greater than or equal to the right value, or the front value is greater than or equal to the back value.
When the box is empty, this method doesn't perform any operation.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).


## Remarks

See the Remarks section for [WriteToSubresource](../gc\reference\graphics\d3d12_x\interfaces\id3d12resource/id3d12resource.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)



[Subresources](https://learn.microsoft.com/windows/desktop/direct3d12/subresources)


