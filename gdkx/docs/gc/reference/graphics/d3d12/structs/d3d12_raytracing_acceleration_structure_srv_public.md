---
author: sdgmiller
title: "D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV (Xbox Series consoles)"
description: "A shader resource view (SRV) structure for storing a raytracing acceleration structure."
kindex: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_acceleration_structure_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV (Xbox Series consoles)  


A shader resource view (SRV) structure for storing a raytracing acceleration structure.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV
{
    D3D12_GPU_VIRTUAL_ADDRESS Location;
} D3D12_RAYTRACING_ACCELERATION_STRUCTURE_SRV
```

### Members
*Location*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The GPU virtual address of the SRV.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles