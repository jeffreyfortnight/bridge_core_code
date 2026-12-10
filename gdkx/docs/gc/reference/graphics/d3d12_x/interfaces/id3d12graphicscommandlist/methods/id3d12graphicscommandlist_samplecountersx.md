---
author: sdgmiller
title: "SampleCountersX (Xbox One family)"
description: "Writes the values of GPU hardware counters to a user-supplied buffer at a user-supplied offset."
kindex:
- ID3D12GraphicsCommandList::SampleCountersX
- SampleCountersX
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SampleCountersX (Xbox One family)  

Writes the values of GPU hardware counters to a user-supplied buffer at a user-supplied offset.    

## Syntax  
  
```cpp
void SampleCountersX(  
         ID3D12GraphicsCommandList* pCommandList,  
         ID3D12Resource* pDestinationBuffer,  
         UINT64 AlignedDestinationBufferOffset  
)  
```  
  
### Parameters  
  
*pDestinationBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource*](../../id3d12resource/id3d12resource.md)  
  
The user-supplied buffer which receives the counter values.    
  
*AlignedDestinationBufferOffset* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The offset (in bytes) within the buffer to which the counter values are written.    
    
### Return value  
Type: void  
  
## Remarks  
  
This function must be called between [ID3D12GraphicsCommandList::StartCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) and [ID3D12GraphicsCommandList::StopCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md). The ID3D12GraphicsCommandList::StartCountersX call determines which counters are retrieved. Call [ID3D12XboxCounterSet::GetCounterDataSizeX](../../id3d12xboxcounterset/methods/id3d12xboxcounterset_getcounterdatasizex.md) to determine the required output buffer space. After the sampling request has reached the GPU, call [ID3D12XboxCounterSet::RetrieveCounterDataX](../../id3d12xboxcounterset/methods/id3d12xboxcounterset_retrievecounterdatax.md) to retrieve the data from the buffer back into an [D3D12XBOX_COUNTER_DATA](../../../structs/d3d12xbox_counter_data.md) struct.  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  

**Supported Platforms**: Xbox One family  
  
## See also  
[D3D12XBOX_COUNTER_DATA](../../../structs/d3d12xbox_counter_data.md)

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

[ID3D12GraphicsCommandList::StartCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

[ID3D12GraphicsCommandList::StopCountersX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

[ID3D12XboxCounterSet](../../id3d12xboxcounterset/id3d12xboxcounterset.md)

[ID3D12XboxCounterSet::GetCounterDataSizeX](../../id3d12xboxcounterset/methods/id3d12xboxcounterset_getcounterdatasizex.md)

[ID3D12XboxCounterSet::RetrieveCounterDataX](../../id3d12xboxcounterset/methods/id3d12xboxcounterset_retrievecounterdatax.md)
  


