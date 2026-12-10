---
author: sdgmiller
title: "CreateCommandListX (Xbox One family)"
description: "Creates a command list."
kindex: ID3D12Device::CreateCommandListX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateCommandListX (Xbox One family)  

Creates a command list.  

## Syntax  
  
```cpp
HRESULT CreateCommandListX(  
         const D3D12XBOX_COMMAND_LIST_DESC* pDesc,  
         ID3D12CommandAllocator* pCommandAllocator,  
         ID3D12PipelineState* pInitialState,  
         REFIID riid,  
         void** ppCommandList  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMMAND_LIST_DESC*](../../../structs/d3d12xbox_command_list_desc.md)  

The description of the command list to create.  

*pCommandAllocator* &nbsp;&nbsp;\_In\_  
Type: ID3D12CommandAllocator*  

A pointer to the [ID3D12CommandAllocator](../../ID3D12CommandAllocator/id3d12commandallocator.md) object from which the device creates command lists.  

*pInitialState* &nbsp;&nbsp;\_In\_opt\_  
Type: ID3D12PipelineState*  

A pointer to the [ID3D12PipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12pipelinestate) object that contains the initial pipeline state for the command list.

This parameter is optional and can be set to NULL. If it's set to NULL, the runtime will set a dummy initial pipeline state so that drivers encounter an undefined state. The overhead for this is low, particularly for a command list, for which the overall cost of recording the command list is much greater than that of setting the initial state. Therefore, if setting the initial pipeline state parameter isn't convenient, there's little cost in not setting it.

*riid* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the command list interface. To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:

```cpp
__uuidof(ID3D12CommandList)  
```

*ppCommandList* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
A pointer to a memory block that receives a pointer to the [ID3D12CommandList](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12commandlist) or [ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md) interface for the command list.  
  
### Return value

Type: HRESULT
  
This method returns **E_OUTOFMEMORY** if there's not enough memory to create the command list. For other possible return values, refer to [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
The device creates command lists from the command allocator. For more information on command allocators, see [CreateCommandAllocator](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandallocator) and [Creating and Recording Command Lists and Bundles](https://learn.microsoft.com/windows/win32/direct3d12/recording-command-lists-and-bundles#creating-command-lists).

For more information on creating command lists, see [CreateCommandList](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcommandlist).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


