---
author: sdgmiller
title: "ID3D12XboxDmaCommandList::Reset (Xbox One family)"
description: "Resets the DMA command list by using the specified allocator and, optionally, the specified initial state of the pipeline."
kindex:
- ID3D12XboxDmaCommandList::Reset
- Reset
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::Reset (Xbox One family)  

Resets the DMA command list by using the specified allocator and, optionally, the specified initial state of the pipeline.  

## Syntax  
  
```cpp
HRESULT Reset(  
         ID3D12CommandAllocator* pAllocator,  
         ID3D12PipelineState* pInitialState  
)  
```  
  
### Parameters  
  
*pAllocator* &nbsp;&nbsp;\_In\_  
Type: [ID3D12CommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12commandallocator)*  
  
A pointer to **ID3D12CommandAllocator** object that defines the command allocator.  

*pInitialState* &nbsp;&nbsp;\_In\_opt\_  
Type: [ID3D12PipelineState](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12pipelinestate)*  
  
 A pointer to a **ID3D12PipelineState** object that defines the initial state of the pipeline.  
  
### Return value

Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).

## Remarks

For more information about command lists and command allocators, see [Creating and Recording Command Lists and Bundles](https://learn.microsoft.com/windows/win32/direct3d12/recording-command-lists-and-bundles#creating-command-lists).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[CreateCommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandallocator)
