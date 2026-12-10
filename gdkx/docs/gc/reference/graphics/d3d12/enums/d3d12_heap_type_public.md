---
author: sdgmiller
title: "D3D12_HEAP_TYPE"
description: "Specifies the type of heap. When resident, heaps reside in a particular physical memory pool with certain CPU cache properties."
kindex: D3D12_HEAP_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1c75d38891d62567ab319fb39deff4525ca3a517
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_heap_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HEAP_TYPE


Specifies the type of heap.
When resident, heaps reside in a particular physical memory pool with certain CPU cache properties.



## Syntax

```cpp
typedef enum D3D12_HEAP_TYPE
{
    D3D12_HEAP_TYPE_DEFAULT = 1,
    D3D12_HEAP_TYPE_UPLOAD = 2,
    D3D12_HEAP_TYPE_READBACK = 3,
    D3D12_HEAP_TYPE_CUSTOM = 4
} D3D12_HEAP_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_HEAP_TYPE_DEFAULT | Specifies the default heap. This heap type experiences the most bandwidth for the GPU, but cannot provide CPU access. The GPU can read and write to the memory from this pool, and resource transition barriers may be changed. The majority of heaps and resources are expected to be located here, and are typically populated through resources in upload heaps.  |
| D3D12_HEAP_TYPE_UPLOAD | Specifies a heap used for uploading. This heap type has CPU access optimized for uploading to the GPU, but does not experience the maximum amount of bandwidth for the GPU. This heap type is best for CPU-write-once, GPU-read-once data; but GPU-read-once is stricter than necessary. GPU-read-once-or-from-cache is an acceptable use-case for the data; but such usages are hard to judge due to differing GPU cache designs and sizes. If in doubt, stick to the GPU-read-once definition or profile the difference on many GPUs between copying the data to a _DEFAULT heap vs. reading the data from an _UPLOAD heap.  Resources in this heap must be created with [D3D12_RESOURCE_STATE](../../d3d12_x/enums/d3d12_resource_states.md)_GENERIC_READ and cannot be changed away from this. The CPU address for such heaps is commonly not efficient for CPU reads.  The following are typical usages for _UPLOAD heaps: <ul> <li>Initializing resources in a _DEFAULT heap with data from the CPU.</li> <li>Uploading dynamic data in a constant buffer that is read, repeatedly, by each vertex or pixel.</li> </ul>  The following are likely not good usages for _UPLOAD heaps: <ul> <li>Re-initializing the contents of a resource every frame.</li> <li>Uploading constant data which is only used every other Draw call, where each Draw uses a non-trivial amount of other data.</li> </ul>  |
| D3D12_HEAP_TYPE_READBACK | Specifies a heap used for reading back. This heap type has CPU access optimized for reading data back from the GPU, but does not experience the maximum amount of bandwidth for the GPU. This heap type is best for GPU-write-once, CPU-readable data. The CPU cache behavior is write-back, which is conducive for multiple sub-cache-line CPU reads.  Resources in this heap must be created with [D3D12_RESOURCE_STATE](../../d3d12_x/enums/d3d12_resource_states.md)_COPY_DEST, and cannot be changed away from this.  |
| D3D12_HEAP_TYPE_CUSTOM | Specifies a custom heap. The application may specify the memory pool and CPU cache properties directly, which can be useful for UMA optimizations, multi-engine, multi-adapter, or other special cases. To do so, the application is expected to understand the adapter architecture to make the right choice. For more details, see [D3D12_FEATURE](./d3d12_feature_public.md)_ARCHITECTURE, [D3D12_FEATURE_DATA_ARCHITECTURE](../structs/d3d12_feature_data_architecture_public.md), and [GetCustomHeapProperties](../interfaces/id3d12device/methods/id3d12device_getcustomheapproperties_public.md).  |

## Remarks

This enum is used by the following API items:


<ul>
<li>
[D3D12_HEAP_DESC](../structs/d3d12_heap_desc_public.md)
</li>
<li>
[D3D12_HEAP_PROPERTIES](../structs/d3d12_heap_properties_public.md)
</li>
<li>
[GetCustomHeapProperties](../interfaces/id3d12device/methods/id3d12device_getcustomheapproperties_public.md)
</li>
</ul>
The heap types fall into two categories: abstracted heap types, and custom heap types.


The following are abstracted heap types:


<ul>
<li>D3D12_HEAP_TYPE_DEFAULT</li>
<li>D3D12_HEAP_TYPE_UPLOAD</li>
<li>D3D12_HEAP_TYPE_READBACK</li>
</ul>
The following is a custom heap type:


<ul>
<li>D3D12_HEAP_TYPE_CUSTOM</li>
</ul>
The abstracted heap types (_DEFAULT, _UPLOAD, and _READBACK) are useful to simplify writing adapter-neutral applications, because such applications don't need to be aware of the adapter memory architecture.
To use an abstracted heap type to simplify writing adapter-neutral applications, the application essentially treats the adapter as if it were a discrete or NUMA adapter.
But, using the heap types enables efficient translation for UMA adapters.
Adapter architecture neutral applications should assume there are two memory pools available, where the pool with the most GPU bandwidth cannot provide CPU access.
The pool with the least GPU bandwidth can have CPU access; but must be either optimized for upload to GPU or readback from GPU.




Note that textures (unlike buffers) can't be heap type UPLOAD or READBACK.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Descriptor Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/descriptor-heaps)

