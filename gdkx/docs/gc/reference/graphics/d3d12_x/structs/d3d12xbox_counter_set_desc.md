---
author: sdgmiller
title: "D3D12XBOX_COUNTER_SET_DESC (Xbox One family)"
description: "Describes a collection of GPU hardware counters which can be sampled at one time."
kindex: D3D12XBOX_COUNTER_SET_DESC
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COUNTER_SET_DESC (Xbox One family)  

Describes a collection of GPU hardware counters which can be sampled at one time.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COUNTER_SET_DESC
{
    UINT Size;
    UINT Version;

    UINT MC_CITF_CID;
    UINT SQ_SHADER_MASK;

    // The remaining fields differ for Xbox One and Xbox Series X&#124;S.
    // See the declaration in the appropriate header.

    // The declaration for Xbox One is in d3d12_x.h.

    // The declaration for Xbox Series X&#124;S is in d3d12_xs.h.
} D3D12XBOX_COUNTER_SET_DESC;
```
  
### Members  
  
*Size*  
Type: UINT  
  
The size of the struct. Should be set equal to sizeof(D3D12XBOX_COUNTER_SET_DESC).  

*Version*  
Type: UINT  
  
The version of the interface. Should be set equal to D3D12XBOX_COUNTER_SET_DESC_VERSION.  

*MC_CITF_CID*  
Type: UINT  
  
Used with certain memory counters to select a client.  

*SQ_SHADER_MASK*  
Type: UINT  
  
Used with SQ counters to restrict to particular shader stages.  

## Remarks  
  
This structure is an input to [ID3D12Device::CreateCounterSetX](../interfaces/id3d12device/methods/id3d12device_createcountersetx.md), which creates an interface used to sample the selected counters.  

See the [GPUBench](https://aka.ms/gdkdl) GXDK sample for an example of usage.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
[ID3D12Device::CreateCounterSetX](../interfaces/id3d12device/methods/id3d12device_createcountersetx.md)

