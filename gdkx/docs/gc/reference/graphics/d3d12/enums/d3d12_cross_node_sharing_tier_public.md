---
author: sdgmiller
title: "D3D12_CROSS_NODE_SHARING_TIER"
description: "Specifies the level of sharing across nodes of an adapter, such as Tier 1 Emulated, Tier 1, or Tier 2."
kindex: D3D12_CROSS_NODE_SHARING_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_cross_node_sharing_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CROSS_NODE_SHARING_TIER


Specifies the level of sharing across nodes of an adapter, such as Tier 1 Emulated, Tier 1, or Tier 2.



## Syntax

```cpp
typedef enum D3D12_CROSS_NODE_SHARING_TIER
{
    D3D12_CROSS_NODE_SHARING_TIER_NOT_SUPPORTED = 0,
    D3D12_CROSS_NODE_SHARING_TIER_1_EMULATED = 1,
    D3D12_CROSS_NODE_SHARING_TIER_1 = 2,
    D3D12_CROSS_NODE_SHARING_TIER_2 = 3,
    D3D12_CROSS_NODE_SHARING_TIER_3 = 4
} D3D12_CROSS_NODE_SHARING_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CROSS_NODE_SHARING_TIER_NOT_SUPPORTED | If an adapter has only 1 node, then cross-node sharing doesn't apply, so the <b>CrossNodeSharingTier</b> member of the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure is set to D3D12_CROSS_NODE_SHARING_NOT_SUPPORTED.  |
| D3D12_CROSS_NODE_SHARING_TIER_1_EMULATED | Tier 1 Emulated. Devices that set the <b>CrossNodeSharingTier</b> member of the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure to D3D12_CROSS_NODE_SHARING_TIER_1_EMULATED have Tier 1 support. However, drivers stage these copy operations through a driver-internal system memory allocation. This will cause these copy operations to consume time on the destination GPU as well as the source.  |
| D3D12_CROSS_NODE_SHARING_TIER_1 | Tier 1. Devices that set the <b>CrossNodeSharingTier</b> member of the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure to D3D12_CROSS_NODE_SHARING_TIER_1 only support the following cross-node copy operations:  <ul> <li>[ID3D12CommandList::CopyBufferRegion](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copybufferregion_public.md)</li> <li>[ID3D12CommandList::CopyTextureRegion](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregion_public.md)</li> <li>[ID3D12CommandList::CopyResource](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copyresource_public.md)</li> </ul>  Additionally, the cross-node resource must be the destination of the copy operation.  |
| D3D12_CROSS_NODE_SHARING_TIER_2 | Tier 2. Devices that set the <b>CrossNodeSharingTier</b> member of the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure to D3D12_CROSS_NODE_SHARING_TIER_2 support all operations across nodes, except for the following:  <ul> <li>Render target views.</li> <li>Depth stencil views.</li> <li>UAV atomic operations. Similar to CPU/GPU interop, shaders may perform UAV atomic operations; however, no atomicity across adapters is guaranteed.</li> </ul> Applications can retrieve the node where a resource/heap exists from the [D3D12_HEAP_DESC](../structs/d3d12_heap_desc_public.md) structure. These values are retrievable for opened resources. The runtime performs the appropriate re-mapping in case the 2 devices are using different UMD-specified node re-mappings.  |
| D3D12_CROSS_NODE_SHARING_TIER_3 | Indicates support for [**D3D12_HEAP_FLAG_ALLOW_SHADER_ATOMICS**](../../d3d12_x/enums/d3d12_heap_flags.md) on heaps that are visible to multiple nodes.  |

## Remarks

This enum is used by the <b>CrossNodeSharingTier</b> member of the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
