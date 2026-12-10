---
author: sdgmiller
title: "ResolveSubresourceRegion"
description: "Copy a region of a multisampled or compressed resource into a non-multisampled or non-compressed resource."
kindex: ID3D12GraphicsCommandList1::ResolveSubresourceRegion
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist1-resolvesubresourceregion.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList1::ResolveSubresourceRegion


Copy a region of a multisampled or compressed resource into a non-multisampled or non-compressed resource.


## Syntax

```cpp
void ResolveSubresourceRegion(
    ID3D12Resource  pDstResource,
    UINT DstSubresource,
    UINT DstX,
    UINT DstY,
    ID3D12Resource  pSrcResource,
    UINT SrcSubresource,
    D3D12_RECT  pSrcRect,
    DXGI_FORMAT Format,
    D3D12_RESOLVE_MODE ResolveMode
)
```

### Parameters
*pDstResource [in]*  
Type: ID3D12Resource *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

Destination resource. Must be created with the <b>D3D11_USAGE_DEFAULT</b> flag and must be single-sampled unless its to be resolved from a compressed resource (<b>D3D12_RESOLVE_MODE_DECOMPRESS</b>); in this case it must have the same sample count as the compressed source.


*DstSubresource [in]*  
Type: UINT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

A zero-based index that identifies the destination subresource. Use [D3D12CalcSubresource](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12calcsubresource) to calculate the subresource index if the parent resource is complex.


*DstX [in]*  
Type: UINT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

The X coordinate of the left-most edge of the destination region. The width of the destination region is the same as the width of the source rect.


*DstY [in]*  
Type: UINT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

The Y coordinate of the top-most edge of the destination region. The height of the destination region is the same as the height of the source rect.


*pSrcResource [in]*  
Type: ID3D12Resource *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

Source resource. Must be multisampled or compressed.


*SrcSubresource [in]*  
Type: UINT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

A zero-based index that identifies the source subresource.


*pSrcRect [in, optional]*  
Type: D3D12_RECT *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_opt_</code>

Specifies the rectangular region of the source resource to be resolved. Passing NULL for <i>pSrcRect</i> specifies that the entire subresource is to be resolved.


*Format [in]*  
Type: DXGI_FORMAT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

A DXGI_FORMAT that specifies how the source and destination resource formats are consolidated.


*ResolveMode [in]*  
Type: D3D12_RESOLVE_MODE

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

Specifies the operation used to resolve the source samples.

When using the <b>D3D12_RESOLVE_MODE_DECOMPRESS</b> operation, the sample count can be larger than 1 as long as the source and destination have the same sample count, and source and destination may specify the same resource as long as the source rect aligns with the destination X and Y coordinates, in which case decompression occurs in place.

When using the <b>D3D12_RESOLVE_MODE_MIN</b>, <b>D3D12_RESOLVE_MODE_MAX</b>, or <b>D3D12_RESOLVE_MODE_AVERAGE</b> operation, the destination must have a sample count of 1.


### Return value
Type: void

None.

## Remarks

ResolveSubresourceRegion operates like [ResolveSubresource](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resolvesubresource_public.md) but allows for only part of a resource to be resolved and for source samples to be resolved in several ways. Partial resolves can be useful in multi-adapter scenarios; for example, when the rendered area has been partitioned across adapters, each adapter might only need to resolve the portion of a subresource that corresponds to its assigned partition.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList1](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


