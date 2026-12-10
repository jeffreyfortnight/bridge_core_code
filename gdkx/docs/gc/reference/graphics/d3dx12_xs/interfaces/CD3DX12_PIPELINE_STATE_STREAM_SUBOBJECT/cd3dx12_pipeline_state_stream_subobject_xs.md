---
author: sdgmiller
title: "CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT (Xbox Series consoles)"
description: "A templated helper structure used to encapsulate subobject type and subobject data pairs as a single object suitable for a stream description."
kindex: CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT (Xbox Series consoles)  

A templated helper structure used to encapsulate subobject type and subobject data pairs as a single object suitable for a stream description.  

## Syntax  
  
```cpp  
template <typename InnerStructType, D3D12_PIPELINE_STATE_SUBOBJECT_TYPE Type, typename DefaultArg = InnerStructType>
class alignas(void*) CD3DX12_PIPELINE_STATE_STREAM_SUBOBJECT
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [InnerStructType& GetX()](./methods/cd3dx12_pipeline_state_stream_subobject_getx_2.md) | Getter to retieve the inner type |  
| [const InnerStructType& GetX()](./methods/cd3dx12_pipeline_state_stream_subobject_getx.md) | Getter to retieve the inner type |  
  
  
  
## Requirements  
  
**Header:** d3dx12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3dx12_xs](../gc\reference\graphics\d3dx12_xs/d3dx12_xs_members.md)  

  
  
  


