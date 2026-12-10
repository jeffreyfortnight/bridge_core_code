---
author: sdgmiller
title: "GetGPUDescriptorHandleForHeapStart"
description: "Gets the GPU descriptor handle that represents the start of the heap."
kindex: ID3D12DescriptorHeap::GetGPUDescriptorHandleForHeapStart
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 3779f83ac4a4c53ae8c8f9ff50ab9eb385f9197b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12descriptorheap-getgpudescriptorhandleforheapstart.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DescriptorHeap::GetGPUDescriptorHandleForHeapStart


Gets the GPU descriptor handle that represents the start of the heap.




## Syntax

```cpp
D3D12_GPU_DESCRIPTOR_HANDLE GetGPUDescriptorHandleForHeapStart(
)
```

### Parameters
### Return value
Type: D3D12_GPU_DESCRIPTOR_HANDLE

Returns the GPU descriptor handle that represents the start of the heap. If the descriptor heap is not shader-visible, a null handle is returned.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12DescriptorHeap](../gc\reference\graphics\d3d12\interfaces\id3d12descriptorheap/id3d12descriptorheap_public.md)

