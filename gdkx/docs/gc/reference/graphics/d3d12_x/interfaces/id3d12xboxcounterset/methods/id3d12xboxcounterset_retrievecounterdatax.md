---
author: sdgmiller
title: "RetrieveCounterDataX (Xbox One family)"
description: "Instruct the GPU to write previously sampled counter values to a C++ struct."
kindex:
- ID3D12XboxCounterSet::RetrieveCounterDataX
- RetrieveCounterDataX
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxCounterSet::RetrieveCounterDataX (Xbox One family)  

Instruct the GPU to write previously sampled counter values to a C++ struct.

## Syntax  
  
```cpp
HRESULT RetrieveCounterDataX(  
         ID3D12Resource* pSourceBuffer,
         UINT64 AlignedSourceBufferOffset,
         D3D12XBOX_COUNTER_DATA* pCounterData
)  
```  
  
### Parameters  
  
*pSourceBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource*](../../id3d12resource/id3d12resource.md)  
  
The buffer from which to retrieve the counter values. This buffer should have been used in a previous call to [ID3D12GraphicsCommandList::SampleCountersX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_samplecountersx.md).  

*AlignedSourceBufferOffset* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The offset from which to retrieve the counter values. This offset should have been used in a previous call to [ID3D12GraphicsCommandList::SampleCountersX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_samplecountersx.md).  

*pCounterData* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_COUNTER_DATA*](../../../structs/d3d12xbox_counter_data.md)  
  
The C++ struct which receives the counter values.  

### Return value  
Type: HRESULT

One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12XboxCounterSet](./id3d12xboxcounterset_getcounterdatasizex.md)

