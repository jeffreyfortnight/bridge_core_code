---
author: sdgmiller
title: "D3D12_RESOURCE_ALLOCATION_INFO"
description: "Describes parameters needed to allocate resources."
kindex: D3D12_RESOURCE_ALLOCATION_INFO
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_allocation_info.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_ALLOCATION_INFO


Describes parameters needed to allocate resources.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_ALLOCATION_INFO
{
    UINT64 SizeInBytes;
    UINT64 Alignment;
} D3D12_RESOURCE_ALLOCATION_INFO
```

### Members
*SizeInBytes*  
Type: UINT64

The size, in bytes, of the resource.


*Alignment*  
Type: UINT64

The alignment value for the resource; one of 4KB (4096), 64KB (65536), or 4MB (4194304) alignment.


## Remarks

This structure is used by the [ID3D12Device::GetResourceAllocationInfo](../interfaces/id3d12device/methods/id3d12device_getresourceallocationinfo_public.md) and [ID3D12Device::GetResourceAllocationInfo1](../interfaces/id3d12device4/methods/id3d12device4_getresourceallocationinfo1_public.md) methods.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RESOURCE_ALLOCATION_INFO](https://learn.microsoft.com/windows/win32/direct3d12/cd3dx12-resource-allocation-info)

[Core structures](https://learn.microsoft.com/windows/win32/direct3d12/direct3d-12-structures)
