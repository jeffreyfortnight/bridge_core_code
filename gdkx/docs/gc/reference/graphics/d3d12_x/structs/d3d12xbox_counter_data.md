---
author: sdgmiller
title: "D3D12XBOX_COUNTER_DATA (Xbox One family)"
description: "Data returned by sampling a set of simultaneously active GPU hardware counters."
kindex: D3D12XBOX_COUNTER_DATA
ms.author: davcook
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_COUNTER_DATA (Xbox One family)  

Data returned by sampling a set of simultaneously active GPU hardware counters. 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_COUNTER_DATA
{
    UINT Size;
    UINT Version;

    // The remaining fields differ for different hardware type.
    // See the appropriate declaration in the appropriate header.

    // The declaration for base Xbox One and Xbox One S was not made explicit, 
    // but it can be found in the GpuBench sample as D3D12XBOX_COUNTER_DURANGO_DATA.

    // The declaration for Xbox One X is in d3d12_x.h.

    // The declaration for Lockhart is D3D12XBOX_COUNTER_LOCKHART_DATA in d3d12_xs.h.

    // The declaration for Anaconda is in d3d12_xs.h.
} D3D12XBOX_COUNTER_DATA;
```
  
### Members  
  
*Size*  
Type: UINT  
  
The size of the struct. Will be set equal to sizeof(D3D12XBOX_COUNTER_DATA).  

*Version*  
Type: UINT  
  
The version of the interface. Will be set equal to D3D12XBOX_COUNTER_SET_DESC_VERSION.  

## Remarks  
  
This structure is the output to [ID3D12XboxCounterSet::RetrieveCounterDataX](../interfaces/id3d12xboxcounterset/methods/id3d12xboxcounterset_retrievecounterdatax.md). For each GPU hardware counter in the counter set, the structure contains as many UINT64 values as there are instances of the corresponding hardware component. The title may wish to take the average, sum, or max over hardware instances, depending on the nature of each counter. 

See the [GPUBench](https://aka.ms/gdkdl) GXDK sample for an example of usage.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
[ID3D12Device::CreateCounterSetX](../interfaces/id3d12device/methods/id3d12device_createcountersetx.md)

