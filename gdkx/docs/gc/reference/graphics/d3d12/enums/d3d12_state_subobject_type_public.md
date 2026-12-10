---
author: sdgmiller
title: "D3D12_STATE_SUBOBJECT_TYPE"
description: "The type of a state subobject. Use with D3D12_STATE_SUBOBJECT."
kindex: D3D12_STATE_SUBOBJECT_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_state_subobject_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATE_SUBOBJECT_TYPE


The type of a state subobject. Use with [D3D12_STATE_SUBOBJECT](../structs/d3d12_state_subobject_public.md).



## Syntax

```cpp
typedef enum D3D12_STATE_SUBOBJECT_TYPE
{
    D3D12_STATE_SUBOBJECT_TYPE_STATE_OBJECT_CONFIG = 0,
    D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE = 1,
    D3D12_STATE_SUBOBJECT_TYPE_LOCAL_ROOT_SIGNATURE = 2,
    D3D12_STATE_SUBOBJECT_TYPE_NODE_MASK = 3,
    D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY = 5,
    D3D12_STATE_SUBOBJECT_TYPE_EXISTING_COLLECTION = 6,
    D3D12_STATE_SUBOBJECT_TYPE_SUBOBJECT_TO_EXPORTS_ASSOCIATION = 7,
    D3D12_STATE_SUBOBJECT_TYPE_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION = 8,
    D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG = 9,
    D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG = 10,
    D3D12_STATE_SUBOBJECT_TYPE_HIT_GROUP = 11,
    D3D12_STATE_SUBOBJECT_TYPE_MAX_VALID = 0
} D3D12_STATE_SUBOBJECT_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_STATE_SUBOBJECT_TYPE_STATE_OBJECT_CONFIG | Subobject type is [D3D12_STATE_OBJECT_CONFIG](../structs/d3d12_state_object_config_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE | Subobject type is [D3D12_GLOBAL_ROOT_SIGNATURE](../structs/d3d12_global_root_signature_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_LOCAL_ROOT_SIGNATURE | Subobject type is [D3D12_LOCAL_ROOT_SIGNATURE](../structs/d3d12_local_root_signature_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_NODE_MASK | Subobject type is [D3D12_NODE_MASK](../structs/d3d12_node_mask_public.md).  <br/> **IMPORTANT** On some versions of the DirectX Runtime, specifying a node via [**D3D12_NODE_MASK**](../structs/d3d12_node_mask_public.md) in a [**D3D12_STATE_SUBOBJECT**](../structs/d3d12_state_subobject_public.md) with type **D3D12_STATE_SUBOBJECT_TYPE_NODE_MASK**, the runtime will incorrectly handle a node mask value of `0`, which should use node #1, which will lead to errors when attempting to use the state object later. Specify an explicit node value of 1, or omit the [**D3D12_NODE_MASK**](../structs/d3d12_node_mask_public.md) subobject to avoid this issue.  |
| D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY | Subobject type is [D3D12_DXIL_LIBRARY_DESC](../structs/d3d12_dxil_library_desc_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_EXISTING_COLLECTION | Subobject type is [D3D12_EXISTING_COLLECTION_DESC](../structs/d3d12_existing_collection_desc_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_SUBOBJECT_TO_EXPORTS_ASSOCIATION | Subobject type is [D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION](../structs/d3d12_subobject_to_exports_association_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION | Subobject type is [D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION](../structs/d3d12_dxil_subobject_to_exports_association_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG | Subobject type is [D3D12_RAYTRACING_SHADER_CONFIG](../structs/d3d12_raytracing_shader_config_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG | Subobject type is [D3D12_RAYTRACING_PIPELINE_CONFIG](../structs/d3d12_raytracing_pipeline_config_public.md).  |
| D3D12_STATE_SUBOBJECT_TYPE_HIT_GROUP | Subobject type is [D3D12_HIT_GROUP_DESC](../structs/d3d12_hit_group_desc_public.md)  |
| D3D12_STATE_SUBOBJECT_TYPE_MAX_VALID | The maximum valid subobject type value. |

## Requirements

**Header:** d3d12_x.h  
**Library:** d3d12_x.lib  
**Supported Platforms**: Xbox One family
