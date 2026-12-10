---
author: sdgmiller
title: "D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT"
description: "Details the adapter's GPU virtual address space limitations, including maximum address bits per resource and per process."
kindex: D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_gpu_virtual_address_support.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT


Details the adapter's GPU virtual address space limitations, including maximum address bits per resource and per process.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT
{
    UINT MaxGPUVirtualAddressBitsPerResource;
    UINT MaxGPUVirtualAddressBitsPerProcess;
} D3D12_FEATURE_DATA_GPU_VIRTUAL_ADDRESS_SUPPORT
```

### Members
*MaxGPUVirtualAddressBitsPerResource*  
Type: UINT

The maximum GPU virtual address bits per resource.

Some adapters have significantly less bits available per resource than per process, while other adapters have significantly greater bits available per resource than per process. The latter scenario tends to happen in less common scenarios, like when running a 32-bit process on certain UMA adapters.
When per resource capabilities are greater than per process, the greater per resource capabilities can only be leveraged by reserved resources or NULL mapped pages.


*MaxGPUVirtualAddressBitsPerProcess*  
Type: UINT

The maximum GPU virtual address bits per process.

When this value is nearly equal to the available residency budget, [Evict](../interfaces/id3d12device/methods/id3d12device_evict_public.md) will not be a feasible option to manage residency. See [MakeResident](../interfaces/id3d12device/methods/id3d12device_makeresident_public.md) for more details.


## Remarks

See the enumeration constant D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT in the [D3D12_FEATURE](../enums/d3d12_feature_public.md) enumeration.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
