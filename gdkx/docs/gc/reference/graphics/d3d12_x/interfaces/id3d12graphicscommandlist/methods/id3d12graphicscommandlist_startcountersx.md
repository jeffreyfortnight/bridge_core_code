---
author: sdgmiller
title: "StartCountersX (Xbox One family)"
description: "Selects a GPU counter set to take samples from."
kindex:
- ID3D12GraphicsCommandList::StartCountersX
- StartCountersX
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::StartCountersX (Xbox One family)  

Selects a GPU counter set to take samples from.    

## Syntax  
  
```cpp
void StartCountersX(  
         ID3D12GraphicsCommandList* pCommandList,  
         ID3D12XboxCounterSet* pCounterSet  
)  
```  
  
### Parameters  
  
*pCounterSet* &nbsp;&nbsp;\_In\_  
Type: ID3D12XboxCounterSet*  
  
The counter set to take samples from. This interface must be created by [ID3D12Device::CreateCounterSetX](../../id3d12device/methods/id3d12device_createcountersetx.md)   
  
  
### Return value  
Type: void
  
## Remarks  
  
The title must call this function to specify which GPU counters it wants to sample. After this call, the title can sample of the selected counters by calling [ID3D12GraphicsCommandList::SampleCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  

**Supported Platforms**: Xbox One family  
  
## See also  
[ID3D12Device::CreateCounterSetX](../../id3d12device/methods/id3d12device_createcountersetx.md)

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

[ID3D12GraphicsCommandList::SampleCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
  
[ID3D12GraphicsCommandList::StopCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


