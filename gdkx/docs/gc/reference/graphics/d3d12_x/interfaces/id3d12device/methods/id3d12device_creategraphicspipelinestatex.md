---
author: sdgmiller
title: "CreateGraphicsPipelineStateX (Xbox One family)"
description: "Creates a graphics-pipeline state object with additional details, such as shader limits and depth, stencil, and pixel shader options."
kindex: ID3D12Device::CreateGraphicsPipelineStateX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateGraphicsPipelineStateX (Xbox One family)  

Creates a graphics-pipeline state object with additional details, such as shader limits and depth, stencil, and pixel shader options.  

## Syntax  
  
```cpp
HRESULT CreateGraphicsPipelineStateX(  
         const D3D12_GRAPHICS_PIPELINE_STATE_DESC* pBaseDesc,  
         UINT NumExtendedDescs,  
         const D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC* pExtendedDescs,  
         REFIID riid,  
         void** ppPipelineState  
)  
```  
  
### Parameters  
  
*pBaseDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_GRAPHICS_PIPELINE_STATE_DESC*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_graphics_pipeline_state_desc)  
  
The address of the base graphics pipeline state description.  

*NumExtendedDescs* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of extended graphics pipeline state descriptions in **pExtendedDescs**.  

*pExtendedDescs* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC*](../../../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md)  
  
A pointer to an array of extended graphics pipeline state descriptions that specify additional graphics pipeline state details, such as shader limits and depth, stencil, and pixel shader options.  

*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
The globally unique identifier (GUID) for the pipeline state interface, [ID3D12PipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12pipelinestate). 

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the pipeline state, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:

```cpp
__uuidof(ID3D12PipelineState)  
```

*ppPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting extended graphics-pipeline state object.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) or **S_RUNTIME_COMPILATION**, which indicates the function succeeded but runtime recompilation of shaders was performed.  
  
S_RUNTIME_COMPILATION is an Xbox-only return value. It will not be returned by [CreateGraphicsPipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate) or [CreateComputePipelineState](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12device-createcomputepipelinestate).  

## Remarks

Use **CreateGraphicsPipelineStateX** to create a graphics-pipeline state object for offchip tessellation. To initialize the defaults in [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](../../../structs/d3d12xbox_derived_graphics_state_desc.md), call [D3D12XboxInitializeDefaultTessellationParameters](../../../functions/d3d12xboxinitializedefaulttessellationparameters.md).

**CreateGraphicsPipelineStateX** is the Xbox-specific version of [CreateGraphicsPipelineState](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate).

## Requirements
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


