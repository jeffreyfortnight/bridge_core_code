---
author: sdgmiller
title: "D3D12_DESCRIPTOR_HEAP_TYPE"
description: "Specifies a type of descriptor heap."
kindex: D3D12_DESCRIPTOR_HEAP_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_descriptor_heap_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DESCRIPTOR_HEAP_TYPE


Specifies a type of descriptor heap.



## Syntax

```cpp
typedef enum D3D12_DESCRIPTOR_HEAP_TYPE
{
    D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_RTV = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_DSV = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES = 0
} D3D12_DESCRIPTOR_HEAP_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV | The descriptor heap for the combination of constant-buffer, shader-resource, and unordered-access views.  |
| D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER | The descriptor heap for the sampler.  |
| D3D12_DESCRIPTOR_HEAP_TYPE_RTV | The descriptor heap for the render-target view.  |
| D3D12_DESCRIPTOR_HEAP_TYPE_DSV | The descriptor heap for the depth-stencil view.  |
| D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES | The number of types of descriptor heaps.  |

## Remarks

This enum is used by the [D3D12_DESCRIPTOR_HEAP_DESC](../structs/d3d12_descriptor_heap_desc_public.md) structure, and the following methods:

<ul>
<li>
[CopyDescriptors](../interfaces/id3d12device/methods/id3d12device_copydescriptors_public.md)
</li>
<li>
[CopyDescriptorsSimple](../interfaces/id3d12device/methods/id3d12device_copydescriptorssimple_public.md)
</li>
<li>
[GetDescriptorHandleIncrementSize](../interfaces/id3d12device/methods/id3d12device_getdescriptorhandleincrementsize_public.md)
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Creating Descriptor Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/creating-descriptor-heaps)



[Descriptor Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/descriptor-heaps)
