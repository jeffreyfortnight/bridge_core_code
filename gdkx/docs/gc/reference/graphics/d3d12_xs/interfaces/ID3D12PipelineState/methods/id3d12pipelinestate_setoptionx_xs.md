---
author: sdgmiller
title: "SetOptionX (Xbox Series consoles)"
description: "Changes shader settings."
kindex:
- ID3D12PipelineState::SetOptionX
- SetOptionX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12PipelineState::SetOptionX (Xbox Series consoles)  

Changes shader settings.  

## Syntax  
  
```cpp
HRESULT SetOptionX(  
         D3D12XBOX_PIPELINE_STATE_OPTION_TYPE type,  
         UINT64 extraFlags,  
         UINT optionSize,  
         const void* pOptionData  
)  
```  
  
### Parameters  
  
*type* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PIPELINE_STATE_OPTION_TYPE](../../../enums/d3d12xbox_pipeline_state_option_type.md)  
  
What setting to change
  
*extraFlags* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Must be 0.
  
*optionSize* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Size of the options in bytes
  
*pOptionData* &nbsp;&nbsp;\_In\_  
Type: void*  
  
Pointer to the buffer to supply the options. Should be one of the data types dependent on the type enum.
  
  
### Return value  
Type: HRESULT
  
S_OK if it worked, an error otherwise
  
## Remarks  

This is only implemented for compute shaders.  
XDXR uses this to set the scratch_en bit on the shaders, to override the number of VGPRs and to override the LDS_SIZE.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12PipelineState](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12PipelineState/id3d12pipelinestate_xs.md)

  
  

