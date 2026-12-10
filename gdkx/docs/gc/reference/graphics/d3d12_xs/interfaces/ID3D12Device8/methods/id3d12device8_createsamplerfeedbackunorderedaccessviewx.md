---
author: sdgmiller
title: "CreateSamplerFeedbackUnorderedAccessViewX (Xbox Series consoles)"
description: "Creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource."
kindex: ID3D12Device8::CreateSamplerFeedbackUnorderedAccessViewX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::CreateSamplerFeedbackUnorderedAccessViewX (Xbox Series consoles)  

CreateSamplerFeedbackUnorderedAccessViewX creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource. This extension API also takes an optional UAV desc to support subresource views of feedback array texture resources.

## Syntax  
  
```cpp
void CreateSamplerFeedbackUnorderedAccessViewX(  
         ID3D12Resource* pTargetedResource,  
         ID3D12Resource* pFeedbackResource,  
         const D3D12_UNORDERED_ACCESS_VIEW_DESC* pDesc,  
         D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor  
)  
```  
  
### Parameters  
  
*pTargetedResource* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12Resource*  
  
A pointer to the ID3D12Resource object that represents the targeted resource. This is typically a reserved resource.
  
*pFeedbackResource* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12Resource*  
  
A pointer to the ID3D12Resource object that represents the feedback map resource.
  
*pDesc* &nbsp;&nbsp;\_In\_opt\_  
Type: D3D12_UNORDERED_ACCESS_VIEW_DESC*  
  
A pointer to a D3D12_UNORDERED_ACCESS_VIEW_DESC structure that describes the unordered-access view.

A null pDesc is used to initialize a default descriptor, if possible. This behavior is identical to the D3D11 null descriptor behavior, where defaults are filled in. This behavior inherits the resource format and dimension (if not typeless) and for buffers UAVs target a full buffer and are typed, and for textures UAVs target the first mip and all array slices. Not all resources support null descriptor initialization.

*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: D3D12_CPU_DESCRIPTOR_HANDLE  
  
Describes the CPU descriptor handle that represents the unordered-access view. This handle can be created in a shader-visible or non-shader-visible descriptor heap.  
  
### Return value  

None

## Remarks  
  
This API ensures that the dimensions of the feedback map meet the power-of-two fraction hardware requirements for collecting sampler feedback against the targeted resource.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

