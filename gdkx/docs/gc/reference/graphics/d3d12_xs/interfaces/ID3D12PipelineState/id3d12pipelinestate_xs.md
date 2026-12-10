---
author: sdgmiller
title: "ID3D12PipelineState (Xbox Series consoles)"
description: "Represents the state of all currently set shaders as well as certain fixed function state objects."
kindex: ID3D12PipelineState
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12PipelineState (Xbox Series consoles)  

Represents the state of all currently set shaders as well as certain fixed function state objects.

## Syntax  
  
```cpp  
class ID3D12PipelineState : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetDescriptorX](./methods/id3d12pipelinestate_getdescriptorx_xs.md) | Gets the descriptor for this ID3D12PipelineState, for using ID3D12GraphicsCommandList::ExecuteIndirect. |  
| [ID3D12PipelineState::GetInformationX](./methods/id3d12pipelinestate_getinformationx_xs.md) | Returns extra information about shaders. |  
| [IsWave32](./methods/id3d12pipelinestate_iswave32_xs.md) | TBD |  
| [SetOptionX](./methods/id3d12pipelinestate_setoptionx_xs.md) | Changes shader settings. |  
| [UsesHardwareGSorHS()](./methods/id3d12pipelinestate_useshardwaregsorhs_2_xs.md) | TBD |  
| [UsesHardwareGSorHS(D3D12XBOX_DESCRIPTOR_PIPELINE_STATE*)](./methods/id3d12pipelinestate_useshardwaregsorhs_xs.md) | TBD |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


