---
author: jstanard
title: "XGCreateBVHComputer2 (Xbox Series consoles)"
description: "Creates a BVH computer with which to decompress and deserialize BVHs"
kindex: XGCreateBVHComputer2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGCreateBVHComputer2 (Xbox Series consoles)  

Creates a BVH computer with which to decompress and deserialize BVHs  

## Syntax  
  
```cpp
HRESULT XGCreateBVHComputer2(  
    _In_  ID3D12Device*   pD3DDevice,
    _Out_ XGBVHComputer** ppComputer
)  
```  
  
### Parameters  

*pD3DDevice* &nbsp;&nbsp;\_In\_  
Type: ID3D12Device*  
  
A pointer to the D3D12 device with which to create GPU resources  

*ppComputer* &nbsp;&nbsp;\_Out\_  
Type: XGBVHComputer**  
  
The created BVH computer  
  
### Return value
Type: HRESULT
  
Returns **S_OK** on success; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). Possible error code values include the following.  

## Remarks

This API was introduced along with GPU-based BVH decompression. It must be used instead of the original XGCreateBVHComputer() to use DecompressBVH_BatchedGPU().  

XGBVHComputer is a reference counted object that will auto-delete when all references are released.  

## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  
[XGBVHComputer](../interfaces/XGBVHComputer/xgbvhcomputer_xs.md)  
[DecompressBVH_BatchedGPU](../interfaces/XGBVHComputer/methods/xgbvhcomputer_decompressbvh_batchedgpu_xs.md)

