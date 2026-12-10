---
author: sdgmiller
title: "D3D12_BARRIER_SUBRESOURCE_RANGE (Xbox Series consoles)"
description: "Allows you to transition logically-adjacent ranges of subresources."
kindex: D3D12_BARRIER_SUBRESOURCE_RANGE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_barrier_subresource_range.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BARRIER_SUBRESOURCE_RANGE (Xbox Series consoles)  


Allows you to transition logically-adjacent ranges of subresources.



## Syntax

```cpp
typedef struct D3D12_BARRIER_SUBRESOURCE_RANGE
{
    UINT IndexOrFirstMipLevel;
    UINT NumMipLevels;
    UINT FirstArraySlice;
    UINT NumArraySlices;
    UINT FirstPlane;
    UINT NumPlanes;
} D3D12_BARRIER_SUBRESOURCE_RANGE
```

### Members
*IndexOrFirstMipLevel*  
Type: UINT

The index of the first mip level in the range; or a subresource index, if *NumMipLevels* is zero. If a subresource index, then you can use the value `0xffffffff` to specify all subresources.


*NumMipLevels*  
Type: UINT

Number of mip levels in the range, or zero to indicate that *IndexOrFirstMipLevel* is a subresource index.


*FirstArraySlice*  
Type: UINT

Index of first array slice in the range. Ignored if *NumMipLevels* is zero.


*NumArraySlices*  
Type: UINT

Number of array slices in the range. Ignored if *NumMipLevels* is zero.


*FirstPlane*  
Type: UINT

First plane slice in the range. Ignored if *NumMipLevels* is zero.


*NumPlanes*  
Type: UINT

Number of plane slices in the range. Ignored if *NumMipLevels* is zero.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also