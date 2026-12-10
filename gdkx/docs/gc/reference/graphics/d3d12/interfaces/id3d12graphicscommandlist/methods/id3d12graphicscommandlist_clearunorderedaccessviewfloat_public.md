---
author: sdgmiller
title: "ClearUnorderedAccessViewFloat"
description: "Sets all the elements in a unordered access view to the specified float values."
kindex: ID3D12GraphicsCommandList::ClearUnorderedAccessViewFloat
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 48f4c0de2ac989bfd25249cec79c0e62fa597e4b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-clearunorderedaccessviewfloat.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ClearUnorderedAccessViewFloat


Sets all of the elements in an unordered-access view (UAV) to the specified float values.


## Syntax

```cpp
void ClearUnorderedAccessViewFloat(
    D3D12_GPU_DESCRIPTOR_HANDLE ViewGPUHandleInCurrentHeap,
    D3D12_CPU_DESCRIPTOR_HANDLE ViewCPUHandle,
    ID3D12Resource  pResource,
    const FLOAT  Values,
    UINT NumRects,
    const D3D12_RECT  pRects
)
```

### Parameters
*ViewGPUHandleInCurrentHeap*  
Type: D3D12_GPU_DESCRIPTOR_HANDLE

A [D3D12_GPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_gpu_descriptor_handle_public.md) that references an initialized descriptor for the unordered-access view (UAV) that is to be cleared. This descriptor must be in a shader-visible descriptor heap, which must be set on the command list via [SetDescriptorHeaps](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).


*ViewCPUHandle*  
Type: D3D12_CPU_DESCRIPTOR_HANDLE

A [D3D12_CPU_DESCRIPTOR_HANDLE](../../../structs/d3d12_cpu_descriptor_handle_public.md) in a non-shader visible descriptor heap that references an initialized descriptor for the unordered-access view (UAV) that is to be cleared.

> **Important:**  
> This descriptor must not be in a shader-visible descriptor heap. This is to allow drivers that implement the clear as a fixed-function hardware operation (rather than as a dispatch) to efficiently read from the descriptor, as shader-visible heaps may be created in **WRITE_BACK** memory (similar to **D3D12_HEAP_TYPE_UPLOAD** heap types), and CPU reads from this type of memory are prohibitively slow.


*pResource*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) interface that represents the unordered-access-view (UAV) resource to clear.


*Values*  
Type: const FLOAT *

A 4-component array that containing the values to fill the unordered-access-view resource with.


*NumRects*  
Type: UINT

The number of rectangles in the array that the *pRects* parameter specifies.


*pRects*  
Type: const D3D12_RECT *

An array of **D3D12_RECT** structures for the rectangles in the resource view to clear. If **NULL**, **ClearUnorderedAccessViewFloat** clears the entire resource view.


### Return value
Type: void

None.

## Remarks

### Runtime validation

For floating-point inputs, the runtime sets denormalized values to 0 (while preserving NANs).

If you want to clear the UAV to a specific bit pattern, consider using [ID3D12GraphicsCommandList::ClearUnorderedAccessViewUint](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).

Validation failure results in the call to [ID3D12GraphicsCommandList::Close](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) returning **E_INVALIDARG**.

### Debug layer

The debug layer issues errors if the input values are outside of a normalized range.

The debug layer issues an error if the subresources referenced by the view aren't in the appropriate state. For **ClearUnorderedAccessViewFloat**, the state must be [D3D12_RESOURCE_STATE_UNORDERED_ACCESS](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList interface](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)


