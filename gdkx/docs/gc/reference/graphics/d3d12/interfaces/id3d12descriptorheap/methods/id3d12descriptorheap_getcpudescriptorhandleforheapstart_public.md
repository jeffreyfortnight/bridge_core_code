---
author: sdgmiller
title: "GetCPUDescriptorHandleForHeapStart"
description: "Gets the CPU descriptor handle that represents the start of the heap."
kindex: ID3D12DescriptorHeap::GetCPUDescriptorHandleForHeapStart
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12descriptorheap-getcpudescriptorhandleforheapstart.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DescriptorHeap::GetCPUDescriptorHandleForHeapStart


Gets the CPU descriptor handle that represents the start of the heap.




## Syntax

```cpp
D3D12_CPU_DESCRIPTOR_HANDLE GetCPUDescriptorHandleForHeapStart(
)
```

### Parameters
### Return value
Type: D3D12_CPU_DESCRIPTOR_HANDLE

Returns the CPU descriptor handle that represents the start of the heap.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12DescriptorHeap](../gc\reference\graphics\d3d12\interfaces\id3d12descriptorheap/id3d12descriptorheap_public.md)

