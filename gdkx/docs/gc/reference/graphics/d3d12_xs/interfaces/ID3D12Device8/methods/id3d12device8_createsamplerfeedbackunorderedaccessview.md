---
author: sdgmiller
title: "CreateSamplerFeedbackUnorderedAccessView (Xbox Series consoles)"
description: "Creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource."
kindex: ID3D12Device8::CreateSamplerFeedbackUnorderedAccessView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::CreateSamplerFeedbackUnorderedAccessView (Xbox Series consoles)  

CreateSamplerFeedbackUnorderedAccessView creates a UAV descriptor for sampler feedback, given a targeted resource and feedback resource.

## Syntax  
  
```cpp
void CreateSamplerFeedbackUnorderedAccessView(  
         ID3D12Resource* pTargetedResource,  
         ID3D12Resource* pFeedbackResource,  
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

  
  

