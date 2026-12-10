---
author: sdgmiller
title: "ClearUnorderedAccessViewUint"
description: "Sets all the elements in a unordered-access view (UAV) to the specified integer values."
kindex: ID3D12GraphicsCommandList::ClearUnorderedAccessViewUint
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 439b8b50e6d3e2c30d27dfa8d10316d25deded0c
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-clearunorderedaccessviewuint.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ClearUnorderedAccessViewUint


Sets all the elements in a unordered-access view (UAV) to the specified integer values.


## Syntax

```cpp
void ClearUnorderedAccessViewUint(
    D3D12_GPU_DESCRIPTOR_HANDLE ViewGPUHandleInCurrentHeap,
    D3D12_CPU_DESCRIPTOR_HANDLE ViewCPUHandle,
    ID3D12Resource  pResource,
    const UINT  Values,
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
Type: const UINT *

A 4-component array that containing the values to fill the unordered-access-view resource with.


*NumRects*  
Type: UINT

The number of rectangles in the array that the *pRects* parameter specifies.


*pRects*  
Type: const D3D12_RECT *

An array of **D3D12_RECT** structures for the rectangles in the resource view to clear. If **NULL**, **ClearUnorderedAccessViewUint** clears the entire resource view.


### Return value
Type: void

None.

## Remarks

### Runtime validation

Validation failure results in the call to [ID3D12GraphicsCommandList::Close](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) returning **E_INVALIDARG**.

### Debug layer

The debug layer issues errors if the input values are outside of a normalized range.

The debug layer issues an error if the subresources referenced by the view aren't in the appropriate state. For **ClearUnorderedAccessViewUint**, the state must be [D3D12_RESOURCE_STATE_UNORDERED_ACCESS](../gc\reference\graphics\d3d12_x\enums/d3d12_resource_states.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList interface](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)


