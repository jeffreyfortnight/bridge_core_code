---
author: sdgmiller
title: "ID3D12PipelineState::GetInformationX (Xbox Series consoles)"
description: "Returns extra information about shaders."
kindex: ID3D12PipelineState::GetInformationX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12PipelineState::GetInformationX (Xbox Series consoles)  

Returns extra information about shaders.

## Syntax  
  
```cpp
HRESULT GetInformationX(  
         D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE info,  
         UINT64 extraOptions,  
         ID3DBlob **ppBlob  
)  
```  
  
### Parameters  
  
*info* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE](../../../enums/d3d12xbox_pipeline_state_information_type.md)  
  
Type of information to request.  
  
*extraOptions* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Must be 0.
  
***ppBlob* &nbsp;&nbsp;\_Out\_  
Type: ID3DBlob  
  
A returned blob whose data layout is governed by the requested data type.  
  
  
### Return value  
Type: HRESULT
  
S_OK if successfull, an error otherwise.  
  
## Remarks  
  
This is currently only implemeted for compute shaders.  
This is currently used by XDXR to retireve the amount of scratch space the shader requires and its symbol table.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md)

  
  

