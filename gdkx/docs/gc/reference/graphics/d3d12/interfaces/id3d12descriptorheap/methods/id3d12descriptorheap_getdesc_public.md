---
author: sdgmiller
title: "ID3D12DescriptorHeap::GetDesc"
description: "Gets the descriptor heap description."
kindex: ID3D12DescriptorHeap::GetDesc
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12descriptorheap-getdesc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DescriptorHeap::GetDesc


Gets the descriptor heap description.




## Syntax

```cpp
D3D12_DESCRIPTOR_HEAP_DESC GetDesc(
)
```

### Parameters
### Return value
Type: D3D12_DESCRIPTOR_HEAP_DESC

The description of the descriptor heap, as a [D3D12_DESCRIPTOR_HEAP_DESC](../../../structs/d3d12_descriptor_heap_desc_public.md) structure.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12DescriptorHeap](../gc\reference\graphics\d3d12\interfaces\id3d12descriptorheap/id3d12descriptorheap_public.md)

