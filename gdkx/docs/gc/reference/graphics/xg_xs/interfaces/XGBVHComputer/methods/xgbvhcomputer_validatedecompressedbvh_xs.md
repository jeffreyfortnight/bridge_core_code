---
author: jstanard
title: "XGBVHComputer::ValidateDecompressedBVH (Xbox Series consoles)"
description: "Validates the decompressed BVH against the original (for debug use)"
kindex: XGBVHComputer::ValidateDecompressedBVH
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGBVHComputer::ValidateDecompressedBVH (Xbox Series consoles)  

Compares two BLASes for equality.  

## Syntax  
  
```cpp
HRESULT ValidateDecompressedBVH(  
    _In_ const void*  OriginalBVHStructure,
    _In_ const void*  DecompressedBVHStructure
)  
```  
  
### Parameters  
  
*OriginalBVHStructure* &nbsp;&nbsp;\_In\_  
Type: const void*  
  
A pointer to the original BVH in CPU-visible memory.  

*DecompressedBVHStructure* &nbsp;&nbsp;\_In\_  
Type: const void*  
  
A pointer to the newly-decompressed BVH in CPU-visible memory.  

### Return value  
Type: HRESULT
  
Returns S_OK when the two BVHs are a match; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  

The two BVHs need not be exactly the same. Some floating point error due to transformed vertices is tolerated.  

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XGBVHComputer](../gc\reference\graphics\xg_xs\interfaces\XGBVHComputer/xgbvhcomputer_xs.md)  
[DecompressBVH](./xgbvhcomputer_decompressbvh_xs.md)  


