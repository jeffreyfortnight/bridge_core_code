---
author: sdgmiller
title: "OMSetRenderTargets"
description: "Sets CPU descriptor handles for the render targets and depth stencil."
kindex: ID3D12GraphicsCommandList::OMSetRenderTargets
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-omsetrendertargets.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::OMSetRenderTargets


Sets CPU descriptor handles for the render targets and depth stencil.


## Syntax

```cpp
void OMSetRenderTargets(
    UINT NumRenderTargetDescriptors,
    const D3D12_CPU_DESCRIPTOR_HANDLE  pRenderTargetDescriptors,
    BOOL RTsSingleHandleToDescriptorRange,
    const D3D12_CPU_DESCRIPTOR_HANDLE  pDepthStencilDescriptor
)
```

### Parameters
*NumRenderTargetDescriptors [in]*  
Type: UINT

The number of entries in the <i>pRenderTargetDescriptors</i> array (ranges between 0 and <b>D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT</b>). If this parameter is nonzero, the number of entries in the array to which pRenderTargetDescriptors points must equal the number in this parameter.


*pRenderTargetDescriptors [in, optional]*  
Type: const D3D12_CPU_DESCRIPTOR_HANDLE *

Specifies an array of [D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md) structures that describe the CPU descriptor handles that represents the start of the heap of render target descriptors. If this parameter is NULL and NumRenderTargetDescriptors is 0, no render targets are bound.


*RTsSingleHandleToDescriptorRange [in]*  
Type: BOOL

<b>True</b> means the handle passed in is the pointer to a contiguous range of <i>NumRenderTargetDescriptors</i>  descriptors.  This case is useful if the set of descriptors to bind already happens to be contiguous in memory (so all that's needed is a handle to the first one).  For example, if  <i>NumRenderTargetDescriptors</i> is 3 then the memory layout is taken as follows:

![Memory layout with parameter set to true](oms_true.png)  

In this case the driver dereferences the handle and then increments the memory being pointed to.

<b>False</b> means that the handle is the first of an array of <i>NumRenderTargetDescriptors</i> handles.  The false case allows an application to bind a set of descriptors from different locations at once. Again assuming that <i>NumRenderTargetDescriptors</i> is 3, the memory layout is taken as follows:

![Memory layout with parameter set to false](oms_false.png)  

In this case the driver dereferences three handles that are expected to be adjacent to each other in memory.


*pDepthStencilDescriptor [in, optional]*  
Type: const D3D12_CPU_DESCRIPTOR_HANDLE *

A pointer to a [D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md) structure that describes the CPU descriptor handle that represents the start of the heap that holds the depth stencil descriptor. If this parameter is NULL, no depth stencil descriptor is bound.


### Return value
Type: void

None.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)

