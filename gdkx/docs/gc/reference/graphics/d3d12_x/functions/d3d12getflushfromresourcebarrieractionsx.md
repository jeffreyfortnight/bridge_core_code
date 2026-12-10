---
author: sdgmiller
title: "D3D12GetFlushFromResourceBarrierActionsX (Xbox One family)"
description: "Masks off compression-related activity from the specified resource barrier actions, and converts it to a set of flushes that can be passed to the ID3D12GraphicsCommandList::FlushPipelineX method."
kindex: D3D12GetFlushFromResourceBarrierActionsX
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12GetFlushFromResourceBarrierActionsX (Xbox One family)  

Masks off compression-related activity from the specified _resource barrier_ actions, and converts it to a set of flushes.

## Syntax  
  
```cpp
D3D12XBOX_FLUSH D3D12GetFlushFromResourceBarrierActionsX(  
         D3D12XBOX_RESOURCE_BARRIER_ACTIONS Actions  
)  
```  
  
### Parameters  
  
*Actions* &nbsp;&nbsp;  
Type: [D3D12XBOX_RESOURCE_BARRIER_ACTIONS](../enums/d3d12xbox_resource_barrier_actions.md)  

Bitwise-OR combination of [D3D12XBOX_RESOURCE_BARRIER_ACTIONS](../enums/d3d12xbox_resource_barrier_actions.md) values to mask and convert.  

### Return value

Type: D3D12XBOX_FLUSH
  
Returns a bitwise-OR combination of [D3D12XBOX_FLUSH](../enums/d3d12xbox_flush.md) values.

## Remarks

To perform the converted flushes, pass the return value to [FlushPipelineX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_flushpipelinex.md).  

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

