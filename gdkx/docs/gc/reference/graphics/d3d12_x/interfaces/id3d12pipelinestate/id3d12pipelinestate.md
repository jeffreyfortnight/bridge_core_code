---
author: sdgmiller
title: "ID3D12PipelineState (Interface contents) (Xbox One family)"
description: "Represents the state of all currently set shaders as well as certain fixed function state objects."
kindex: ID3D12PipelineState
ms.author: mattbron
ms.topic: conceptual
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12PipelineState (Xbox One family)  

Represents the state of all currently set shaders as well as certain fixed function state objects.

## Syntax  
  
```cpp  
class ID3D12PipelineState : public ID3D12Pageable  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetDescriptorX](./methods/id3d12pipelinestate_getdescriptorx.md) | Gets the descriptor for this ID3D12PipelineState, for using ID3D12GraphicsCommandList::ExecuteIndirect. |  
  
  
## Remarks  
  
On Xbox One, this interface contains (1) the [ID3D12PipelineState](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12pipelinestate) methods in the Direct3D 12 Reference and (2) the Xbox One extension methods documented here.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


