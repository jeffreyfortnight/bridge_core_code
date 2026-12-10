---
author: jstanard
title: "XGBVHComputer (Xbox Series consoles)"
description: "Provides an interface for deserializing and decompressing raytracing acceleration structures (i.e. BVHs)."
kindex: XGBVHComputer
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer (Xbox Series consoles)  

Provides an interface for deserializing and decompressing raytracing acceleration structures (i.e. BVHs).  

## Syntax  
  
```cpp  
class XGBVHComputer  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [XGBVHComputer::DecompressBVH_BatchedGPU](./methods/xgbvhcomputer_decompressbvh_batchedgpu_xs.md) | Decompress one or more BVHs using the GPU |  
| [XGBVHComputer::DecompressBVH](./methods/xgbvhcomputer_decompressbvh_xs.md) | Deserializes a raytracing acceleration structure "in place". This avoids a redundant memory copy after loading from disk. |  
| [XGBVHComputer::DeserializeBVH](./methods/xgbvhcomputer_deserializebvh_xs.md) | Deserializes a raytracing acceleration structure "in place". This avoids a redundant memory copy after loading from disk. |  
| [XGBVHComputer::GetRequiredGpuScratchSizeInBytes](./methods/xgbvhcomputer_getrequiredgpuscratchsizeinbytes_xs.md) | Query the amount of GPU scratch memory necessary to decompress the BVH using the GPU |  
| [XGBVHComputer::ValidateDecompressedBVH](./methods/xgbvhcomputer_validatedecompressedbvh_xs.md) | Validates the decompressed BVH against the original (for debug use) |  
  
  
## Remarks  
  
The class is reference-counted and will delete itself when its reference count reaches zero.  

## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  
[XGCreateBVHComputer](../../functions/xgcreatebvhcomputer_xs.md)  
[XGCreateBVHComputer2](../../functions/xgcreatebvhcomputer2_xs.md)  
[DeserializeBVH](./methods/xgbvhcomputer_deserializebvh_xs.md)  
[DecompressBVH](./methods/xgbvhcomputer_decompressbvh_xs.md)  
[DecompressBVH_BatchedGPU](./methods/xgbvhcomputer_decompressbvh_batchedgpu_xs.md)  


