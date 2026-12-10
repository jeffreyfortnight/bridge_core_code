---
author: sdgmiller
title: "CreateMinMipShaderResourceViewX (Xbox Series consoles)"
description: "Creates a MinMip map shader resource view given a targeted resource (or desc) combined with a MinMip resource."
kindex: ID3D12Device8::CreateMinMipShaderResourceViewX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::CreateMinMipShaderResourceViewX (Xbox Series consoles)  

CreateMinMipShaderResourceViewX is an Xbox extension API that creates a MinMip map shader resource view given a targeted resource (or desc) combined with a MinMip resource. Similar to the creation of a feedback map UAV, this API combines together attributes from the targeted resource (width, height, mip levels) with attributes from the MinMip map resource (width, height, format) to produce a linked resource descriptor.

## Syntax  
  
```cpp
void CreateMinMipShaderResourceViewX(  
         ID3D12Resource* pTargetedResource,  
         const D3D12_RESOURCE_DESC* pTargetedResourceDesc,  
         ID3D12Resource* pMinMipResource,  
         const D3D12_SHADER_RESOURCE_VIEW_DESC* pDesc,  
         D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor  
)  
```  
  
### Parameters  
  
*pTargetedResource* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12Resource*  
  
The ID3D12Resource interface pointer of the targeted texture resource object. This is expected to be a reserved resource. Either pTargetedResource or pTargetedResourceDesc must be non-null.
  
*pTargetedResourceDesc* &nbsp;&nbsp;\_In\_opt\_  
Type: D3D12_RESOURCE_DESC*  
  
The resource description of the targeted texture resource object. It may be convenient to create a MinMip shader resource view using a resource's description instead of a specific resource object. Either pTargetedResource or pTargetedResourceDesc must be non-null.
  
*pMinMipResource* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12Resource*  
  
The ID3D12Resource interface pointer of the MinMip texture resource object.
  
*pDesc* &nbsp;&nbsp;\_In\_opt\_  
Type: D3D12_SHADER_RESOURCE_VIEW_DESC*  
  
A pointer to a D3D12_SHADER_RESOURCE_VIEW_DESC structure that describes the shader-resource view.

A null pDesc is used to initialize a default descriptor, if possible. This behavior is identical to the D3D11 null descriptor behavior, where defaults are filled in. This behavior inherits the resource format and dimension (if not typeless) and for buffers SRVs target a full buffer and are typed (not raw or structured), and for textures SRVs target a full texture, all mips and all array slices. Not all resources support null descriptor initialization.
  
*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: D3D12_CPU_DESCRIPTOR_HANDLE  
  
Describes the CPU descriptor handle that represents the shader-resource view. This handle can be created in a shader-visible or non-shader-visible descriptor heap.
  
  
### Return value  

None  

## Remarks  
  
The MinMip map resource must have the following:

1. Dimensions that are a power-of-two fraction of the dimensions of the targeted resource 
2. A format of R8_UINT 
3. A MipLevels count of 1 

MinMip map resources are recommended to have a swizzle mode of D3D12XBOX_TEXTURE_LAYOUT_SWIZZLE_MODE_256B_S, because these resources are expected to be small.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

