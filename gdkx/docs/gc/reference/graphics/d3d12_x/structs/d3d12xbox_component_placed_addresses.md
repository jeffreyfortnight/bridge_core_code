---
author: sdgmiller
title: "D3D12XBOX_COMPONENT_PLACED_ADDRESSES (Xbox One family)"
description: "A union used by ID3D12Device::CreateComponentPlacedResourceX."
kindex: D3D12XBOX_COMPONENT_PLACED_ADDRESSES
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COMPONENT_PLACED_ADDRESSES (Xbox One family)  

Stores component locations for use by [CreateComponentPlacedResourceX](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex.md).

## Syntax  
  
```cpp
typedef struct
{
    union
    {
        struct
        {
            D3D12_GPU_VIRTUAL_ADDRESS BaseAddress;
        } Resource;
        struct
        {
            D3D12_GPU_VIRTUAL_ADDRESS ColorSamples;
            D3D12_GPU_VIRTUAL_ADDRESS CMask;
            D3D12_GPU_VIRTUAL_ADDRESS DCC;
        } NonAARenderTarget;
        struct
        {
            D3D12_GPU_VIRTUAL_ADDRESS ColorSamples;
            D3D12_GPU_VIRTUAL_ADDRESS CMask;
            D3D12_GPU_VIRTUAL_ADDRESS FragmentMask;
            D3D12_GPU_VIRTUAL_ADDRESS DCC;
        } AARenderTarget;
        struct
        {
            D3D12_GPU_VIRTUAL_ADDRESS DepthSamples;
            D3D12_GPU_VIRTUAL_ADDRESS HTile;
        } DepthTarget;
        struct
        {
            D3D12_GPU_VIRTUAL_ADDRESS DepthSamples;
            D3D12_GPU_VIRTUAL_ADDRESS HTile;
            D3D12_GPU_VIRTUAL_ADDRESS StencilSamples;
        } DepthStencilTarget;
    };
} D3D12XBOX_COMPONENT_PLACED_ADDRESSES;
```
  
### Members  
  
*Resource.BaseAddress*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
Specifies the base address of the resource.  

*NonAARenderTarget.ColorSamples*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the color samples for the non-AA render target.  
  
*NonAARenderTargetCMask*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the CMask for the non-AA render target.  
  
*NonAARenderTarget.DCC*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the DCC key surface associated with the non-AA render target.  

*AARenderTarget.ColorSamples*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address) 
  
The address of the color samples for the AA render target.  
  
*AARenderTarget.CMask*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the CMask for the AA render target.  
  
*AARenderTarget.FragmentMask*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address) 
  
The address of the fragment mask for the AA render target.  
  
*AARenderTarget.DCC*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the DCC key surface associated with the AA render target.  
  
*DepthTarget.DepthSamples*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the depth samples for the depth target.  
  
*DepthTarget.HTile*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of *HTile* for the depth target.  

*DepthStencilTargetDepthSamples*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the depth samples for the depth target.
  
*DepthStencilTarget/HTile*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The address of *HTile* for the depth target.  
  
*DepthStencilTarget.StencilSamples*  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The address of the stencil samples for the depth stencil target.  
  
## Remarks  
  
This structure is used by [CreateComponentPlacedResourceX](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex.md) and [CreateComponentPlacedResourceX1](../interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex1.md).  

**D3D12XBOX_COMPONENT_PLACED_ADDRESSES** is a helper structure that **CreateComponentPlacedResourceX** uses to specify the location a the following components: **Resource**, **NonAARenderTarget**, **AARenderTarget**, **DepthTarget**, and **DepthStencilTarget**.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

