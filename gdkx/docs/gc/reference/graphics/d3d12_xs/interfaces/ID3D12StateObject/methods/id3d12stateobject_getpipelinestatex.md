---
author: sdgmiller
title: "GetPipelineStateX (Xbox Series consoles)"
description: "Retrieves the parent state object."
kindex: ID3D12StateObject::GetPipelineStateX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12StateObject::GetPipelineStateX (Xbox Series consoles)  

Retrieves the owned pipeline state. Reference counter is not updated.

## Syntax  
  
```cpp
void GetPipelineStateX(  
         ID3D12PipelineState** ppPipelineState  
)  
```  
  
### Parameters  
  
*ppPipelineState* &nbsp;&nbsp;\_Out\_  
Type: ID3D12PipelineState**  
  
The pointer to the owning State Object  
  
  
### Return value  
Type: void
  
None  

    
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12StateObject](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12StateObject/id3d12stateobject.md)

  
  

