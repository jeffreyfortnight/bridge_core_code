---
author: sdgmiller
title: "StopCountersX (Xbox One family)"
description: "Ends a period of sampling GPU counters."
kindex:
- ID3D12GraphicsCommandList::StopCountersX
- StopCountersX
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::StopCountersX (Xbox One family)  

Ends a period of sampling GPU counters.    

## Syntax  
  
```cpp
void StopCountersX(  
         ID3D12GraphicsCommandList* pCommandList  
)  
```  
  
### Parameters  
  
### Return value  
Type: void
  
## Remarks  
  
The title should call this function to end GPU sampling which was begun by an earlier call to [ID3D12GraphicsCommandList::StartCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) and to unbind the counter set from that call.  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  

**Supported Platforms**: Xbox One family  
  
## See also  
[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

[ID3D12GraphicsCommandList::StartCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)
  
  


