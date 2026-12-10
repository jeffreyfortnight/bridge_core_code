---
author: jstanard
title: "XGBVHComputer::GetRequiredGpuScratchSizeInBytes (Xbox Series consoles)"
description: "Query the amount of GPU scratch memory necessary to decompress the BVH using the GPU"
kindex: XGBVHComputer::GetRequiredGpuScratchSizeInBytes
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer::GetRequiredGpuScratchSizeInBytes (Xbox Series consoles)  

Query the amount of GPU scratch memory necessary to decompress the BVH using the GPU.  

## Syntax  
  
```cpp
UINT64 GetRequiredGpuScratchSizeInBytes(  
    _In_ UINT NumGeometry
)  
```  
  
### Parameters  
  
*NumGeometry* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of geometry inputs (triangle lists) in the BVH's build description.  

### Return value  
Type: UINT64
  
Returns the amount of scratch memory needed as a size in bytes.  
  
## Remarks  

This method is to be used in tandem with DecompressBVH_BatchedGPU() to reserve scratch memory for each BVH being decompressed.  

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGBVHComputer](../gc\reference\graphics\xg_xs\interfaces\XGBVHComputer/xgbvhcomputer_xs.md)  
[DecompressBVH_BatchedGPU](./xgbvhcomputer_decompressbvh_batchedgpu_xs.md)  


