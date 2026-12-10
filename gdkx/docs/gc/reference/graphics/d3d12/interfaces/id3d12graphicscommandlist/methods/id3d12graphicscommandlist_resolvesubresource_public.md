---
author: sdgmiller
title: "ResolveSubresource"
description: "Copy a multi-sampled resource into a non-multi-sampled resource."
kindex: ID3D12GraphicsCommandList::ResolveSubresource
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-resolvesubresource.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ResolveSubresource


Copy a multi-sampled resource into a non-multi-sampled resource.


## Syntax

```cpp
void ResolveSubresource(
    ID3D12Resource  pDstResource,
    UINT DstSubresource,
    ID3D12Resource  pSrcResource,
    UINT SrcSubresource,
    DXGI_FORMAT Format
)
```

### Parameters
*pDstResource*  
Type: ID3D12Resource *

Destination resource. Must be a created on a [D3D12_HEAP_TYPE_DEFAULT](../../../enums/d3d12_heap_type_public.md) heap and be single-sampled. See [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md).


*DstSubresource*  
Type: UINT

A zero-based index, that identifies the destination subresource. Use [D3D12CalcSubresource](https://learn.microsoft.com/windows/win32/direct3d12/d3d12calcsubresource) to calculate the subresource index if the parent resource is complex.


*pSrcResource*  
Type: ID3D12Resource *

Source resource. Must be multisampled.


*SrcSubresource*  
Type: UINT

The source subresource of the source resource.


*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format) that indicates how the multisampled resource will be resolved to a single-sampled resource. See remarks.


### Return value
Type: void

None.

## Remarks

<h3><a id="Debug_layer"></a><a id="debug_layer"></a><a id="DEBUG_LAYER"></a>Debug layer</h3>
The debug layer will issue an error if the subresources referenced by the source view is not in the  [D3D12_RESOURCE_STATE_RESOLVE_SOURCE](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md) state.

The debug layer will issue an error if the destination buffer is not in the  [D3D12_RESOURCE_STATE_RESOLVE_DEST](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md) state.

The source and destination resources must be the same resource type and have the same dimensions. In addition, they must have compatible formats. There are three scenarios for this:

<table>
<tr>
<th>Scenario</th>
<th>Requirements</th>
</tr>
<tr>
<td>Source and destination are prestructured and typed</td>
<td>Both the source and destination must have identical formats and that format must be specified in the Format parameter.</td>
</tr>
<tr>
<td>One resource is prestructured and typed and the other is prestructured and typeless</td>
<td>The typed resource must have a format that is compatible with the typeless resource (i.e. the typed resource is DXGI_FORMAT_R32_FLOAT and the typeless resource is DXGI_FORMAT_R32_TYPELESS). The format of the typed resource must be specified in the Format parameter.</td>
</tr>
<tr>
<td>Source and destination are prestructured and typeless</td>
<td>Both the source and destination must have the same typeless format (i.e. both must have DXGI_FORMAT_R32_TYPELESS), and the Format parameter must specify a format that is compatible with the source and destination (i.e. if both are DXGI_FORMAT_R32_TYPELESS then DXGI_FORMAT_R32_FLOAT could be specified in the Format parameter).
For example, given the DXGI_FORMAT_R16G16B16A16_TYPELESS format:


<ul>
<li>The source (or dest) format could be DXGI_FORMAT_R16G16B16A16_UNORM</li>
<li>The dest (or source) format could be DXGI_FORMAT_R16G16B16A16_FLOAT</li>
</ul>
</td>
</tr>
</table>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

[Subresources](https://learn.microsoft.com/windows/win32/direct3d12/subresources)

