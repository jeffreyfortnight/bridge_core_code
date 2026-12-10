---
author: sdgmiller
title: "ID3D12GraphicsCommandList::ClearRenderTargetView (Xbox Series consoles)"
description: "Sets all the elements in a render target to one value."
kindex: ID3D12GraphicsCommandList::ClearRenderTargetView
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ClearRenderTargetView (Xbox Series consoles)  

## Syntax

```cpp
void ClearRenderTargetView(
    _In_ D3D12_CPU_DESCRIPTOR_HANDLE RenderTargetView,
    _In_ const FLOAT ColorRGBA[4],
    _In_ UINT NumRects,
    _In_reads_(NumRects) const D3D12_RECT* pRects
)
```

Sets all the elements in a render target to one value.


### Parameters
*RenderTargetView [in]*  
Type: <b>D3D12_CPU_DESCRIPTOR_HANDLE</b>

Specifies a D3D12_CPU_DESCRIPTOR_HANDLE structure that describes the CPU descriptor handle that represents the start of the heap for the render target to be cleared.

*ColorRGBA [in]*  
Type: <b>const FLOAT[4]</b>

A 4-component array that represents the color to fill the render target with.

*NumRects [in]*  
Type: <b>UINT</b>

The number of rectangles in the array that the <i>pRects</i> parameter specifies.

*pRects [in]*  
Type: <b>const D3D12_RECT*</b>

An array of <b>D3D12_RECT</b> structures for the rectangles in the resource view to clear. If <b>NULL</b>, <b>ClearRenderTargetView</b> clears the entire resource view.

### Return value
Type: void

None.

## Remarks

<b>ClearRenderTargetView</b> may be used to initialize resources which alias the same heap memory. See CreatePlacedResource for more details.

### Xbox specific notes

Passing a value of -1 for the RectCount and nullptr for the pRects parameters will activate a special purpose clear operation to specific configurations of MSAA rendertargets.
This special clear will only clear the DCC metadata surface of a 4x or 8x MSAA rendertarget that uses DCC but not fragment mask (FMask).
This special clear will have the effect of only clearing samples 0-1 while leaving samples 2 and higher uninitialized.

### Runtime validation
For floating-point inputs, the runtime will set denormalized values to 0 (while preserving NANs).

Validation failure will result in the call to Close returning <b>E_INVALIDARG</b>.


### Debug layer
The debug layer will issue errors if the input colors are denormalized.

The debug layer will issue an error if the subresources referenced by the view are not in the appropriate state.
For <b>ClearRenderTargetView</b>, the state must be D3D12_RESOURCE_STATE_RENDER_TARGET.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


