---
author: sdgmiller
title: "CreateCounterSetX (Xbox One family)"
description: "Creates a set of GPU hardware counters which can be sampled."
kindex:
- ID3D12Device::CreateCounterSetX
- CreateCounterSetX
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::CreateCounterSetX (Xbox One family)  

Creates a set of GPU hardware counters which can be sampled.

## Syntax  
  
```cpp
HRESULT CreateComputePipelineStateX(  
         const D3D12XBOX_COUNTER_SET_DESC* pCounterSetDesc,  
         REFIID riid,  
         void** ppCounterSet  
)  
```  
  
### Parameters  
  
*pCounterSetDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COUNTER_SET_DESC*](../../../structs/d3d12xbox_counter_set_desc.md)  
  
The address of the counter set description.  

*riid* &nbsp;&nbsp;  
Type: REFIID  
  
The globally unique identifier (GUID) for the counter set interface, [ID3D12XboxCounterSet](../../id3d12xboxcounterset/id3d12xboxcounterset.md).

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the counter set, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro.

*ppPipelineState* &nbsp;&nbsp;\_Outptr\_  
Type: void**  
  
The resulting [ID3D12XboxCounterSet](../../id3d12xboxcounterset/id3d12xboxcounterset.md) object.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).

## Remarks

[ID3D12GraphicsCommandList::StartCountersX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_startcountersx.md) can use the resulting counter set object to begin sampling the GPU hardware counters.

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[D3D12XBOX_COUNTER_SET_DESC](../../../structs/d3d12xbox_counter_set_desc.md)

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)

[ID3D12GraphicsCommandList::StartCountersX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_startcountersx.md)


