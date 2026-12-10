---
author: sdgmiller
title: "ID3D12GraphicsCommandList2::ResetX (Xbox One family)"
description: "Resets a command list back to its initial state as if a new command list was just created."
kindex: ID3D12GraphicsCommandList2::ResetX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList2::ResetX (Xbox One family)  

Resets a command list back to its initial state as if a new command list was just created.

## Syntax  
  
```cpp
HRESULT ResetX(  
         ID3D12CommandAllocator* pAllocator,  
         ID3D12PipelineState* pInitialState,  
         D3D12XBOX_COMMAND_LIST_RESET_FLAGS Flags  
)  
```  
  
### Parameters  
  
*pAllocator* &nbsp;&nbsp;\_In\_  
Type: [ID3D12CommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12commandallocator)*  
  
A pointer to **ID3D12CommandAllocator** object that defines the command allocator.  
  
*pInitialState* &nbsp;&nbsp;\_In\_opt\_  
Type: [ID3D12PipelineState](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12pipelinestate)*  
  
 A pointer to a **ID3D12PipelineState** object that defines the initial state of the pipeline.  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMMAND_LIST_RESET_FLAGS](../../../enums/d3d12xbox_command_list_reset_flags_x.md)  
  
Xbox extension flags for command list reset.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).
  
## Remarks  
  
For more information about command lists and command allocators, see [Creating and Recording Command Lists and Bundles](https://learn.microsoft.com/windows/win32/direct3d12/recording-command-lists-and-bundles#creating-command-lists).

Pass the [D3D12XBOX_COMMAND_LIST_RESET_FLAGS_MINIMAL_STATE](../gc\reference\graphics\d3d12_xs\enums/d3d12xbox_command_list_reset_flags.md) flag to avoid default state being recorded into the list during reset.
  
* Note: 
When executing Command List(s) the first Command List in the array must **not** have been reset with the [D3D12XBOX_COMMAND_LIST_RESET_FLAGS_MINIMAL_STATE](../gc\reference\graphics\d3d12_xs\enums/d3d12xbox_command_list_reset_flags.md) flag.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib  
  
**Supported Platforms**: Xbox One family
  
## See also  
[ID3D12GraphicsCommandList2](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


