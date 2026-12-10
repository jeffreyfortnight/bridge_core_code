---
author: sdgmiller
title: "CreateSamplerX (Xbox One family)"
description: "Creates a sampler object that encapsulates the sampling information for a texture on Xbox."
kindex: ID3D12Device::CreateSamplerX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateSamplerX (Xbox One family)  

Creates a sampler object that encapsulates the sampling information for a texture on Xbox.  

## Syntax  
  
```cpp
void CreateSamplerX(  
         const D3D12XBOX_SAMPLER_DESC* pDesc,  
         D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SAMPLER_DESC*](../../../structs/d3d12xbox_sampler_desc.md)  
  
A pointer to a sampler description that specifies the details of a sampler, such as filtering, address modes, Level-of-Detail (LOD), anisotropy, comparison options, border color, and performance-versus-quality preferences.  

*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: [D3D12_CPU_DESCRIPTOR_HANDLE](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_cpu_descriptor_handle)  
  
Describes the CPU descriptor handle that represents the start of the heap that contains the sampler.  
  
### Return value

Type: void

## Remarks

Creates a sampler descriptor that fully describes an object to the GPU, in a GPU-specific, opaque format.

This method is an Xbox-specific version of [CreateSampler](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createsampler).

For more information on descriptors, see [Descriptors Overview](https://learn.microsoft.com/windows/win32/direct3d12/descriptors-overview).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


