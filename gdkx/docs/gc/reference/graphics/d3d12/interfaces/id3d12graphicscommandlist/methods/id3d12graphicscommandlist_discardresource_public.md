---
author: sdgmiller
title: "DiscardResource"
description: "Discards a resource."
kindex: ID3D12GraphicsCommandList::DiscardResource
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-discardresource.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DiscardResource


Indicates that the contents of a resource don't need to be preserved. The function may re-initialize resource metadata in some cases.


## Syntax

```cpp
void DiscardResource(
    ID3D12Resource  pResource,
     const D3D12_DISCARD_REGION* pRegion
)
```

### Parameters
*pResource*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) interface for the resource to discard.


*pRegion*  
Type: [in, optional] <b>const [D3D12_DISCARD_REGION](../../../structs/d3d12_discard_region_public.md)*</b>

A pointer to a [D3D12_DISCARD_REGION](../../../structs/d3d12_discard_region_public.md) structure that describes details for the discard-resource operation.


### Return value
Type: void

None.

## Remarks

The semantics of <b>DiscardResource</b> change based on the command list type.

For [D3D12_COMMAND_LIST_TYPE_DIRECT](../gc\reference\graphics\d3d12_x\enums/d3d12_command_list_type.md), the following two rules apply:

<ul>
<li>When a resource has the [D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_flags.md) flag, <b>DiscardResource</b> must be called when the discarded subresource regions are in the [D3D12_RESOURCE_STATE_RENDER_TARGET](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md) resource barrier state.</li>
<li>When a resource has the [D3D12_RESOURCE_FLAG _ALLOW_DEPTH_STENCIL](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_flags.md) flag, <b>DiscardResource</b> must be called when the discarded subresource regions are in the [D3D12_RESOURCE_STATE_DEPTH_WRITE](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md).
</li>
</ul>
For [D3D12_COMMAND_LIST_TYPE_COMPUTE](../gc\reference\graphics\d3d12_x\enums/d3d12_command_list_type.md), the following rule applies:

<ul>
<li>The resource must have the [D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_flags.md) flag, and <b>DiscardResource</b> must be called when the discarded subresource regions are in the [D3D12_RESOURCE_STATE_UNORDERED_ACCESS](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md) resource barrier state.</li>
</ul>
<b>DiscardResource</b> is not supported on command lists with either [D3D12_COMMAND_LIST_TYPE_BUNDLE](../gc\reference\graphics\d3d12_x\enums/d3d12_command_list_type.md) nor <b>D3D12_COMMAND_LIST_TYPE_COPY</b>.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

[Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12)

