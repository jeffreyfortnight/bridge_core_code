---
author: sdgmiller
title: "D3D12XBOX_PIPELINE_STATE_OPTION_TYPE (Xbox Series consoles)"
description: "Used to set PSO options."
kindex: D3D12XBOX_PIPELINE_STATE_OPTION_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIPELINE_STATE_OPTION_TYPE (Xbox Series consoles)  

Used to set PSO options.

## Syntax  
  
```cpp
enum D3D12XBOX_PIPELINE_STATE_OPTION_TYPE    
{  
    D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_ENABLE_USE_OF_PRIVATE_SCRATCH,  
    D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_NUM_VGPRS,  
    D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_LDS_SIZE_IN_DWORDS_PER_THREADGROUP,  
    D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_EXCP_EN  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_ENABLE_USE_OF_PRIVATE_SCRATCH | Program SCRATCH_EN   |  
| D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_NUM_VGPRS | Program number of VGPRs   |  
| D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_LDS_SIZE_IN_DWORDS_PER_THREADGROUP | Program LDS_SIZE   |  
| D3D12XBOX_PIPELINE_STATE_OPTION_TYPE_SET_EXCP_EN | Set TRAP_EN and other options   |  
  
## Remarks  
  
Mutate a compute PSO in place. Used by XDXR.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

