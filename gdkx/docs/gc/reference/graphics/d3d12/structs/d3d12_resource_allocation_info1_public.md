---
author: sdgmiller
title: "D3D12_RESOURCE_ALLOCATION_INFO1"
description: "Describes parameters needed to allocate resources, including offset."
kindex: D3D12_RESOURCE_ALLOCATION_INFO1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_allocation_info1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_ALLOCATION_INFO1


Describes parameters needed to allocate resources, including offset.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_ALLOCATION_INFO1
{
    UINT64 Offset;
    UINT64 Alignment;
    UINT64 SizeInBytes;
} D3D12_RESOURCE_ALLOCATION_INFO1
```

### Members
*Offset*  
Type: UINT64

The offset, in bytes, of the resource.


*Alignment*  
Type: UINT64

The alignment value for the resource; one of 4KB (4096), 64KB (65536), or 4MB (4194304) alignment.


*SizeInBytes*  
Type: UINT64

The size, in bytes, of the resource.


## Remarks

This structure is used by the [ID3D12Device::GetResourceAllocationInfo1](../interfaces/id3d12device4/methods/id3d12device4_getresourceallocationinfo1_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
