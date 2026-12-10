---
author: sdgmiller
title: "D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE"
description: "Represents a GPU virtual address range and stride."
kindex: D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_gpu_virtual_address_range_and_stride.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE


Represents a GPU virtual address range and stride.



## Syntax

```cpp
typedef struct D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE
{
    D3D12_GPU_VIRTUAL_ADDRESS StartAddress;
    UINT64 SizeInBytes;
    UINT64 StrideInBytes;
} D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE
```

### Members
*StartAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The beginning of the virtual address range.


*SizeInBytes*  
Type: UINT64

The size of the virtual address range, in bytes.


*StrideInBytes*  
Type: UINT64

Defines the record-indexing stride within the memory range.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family