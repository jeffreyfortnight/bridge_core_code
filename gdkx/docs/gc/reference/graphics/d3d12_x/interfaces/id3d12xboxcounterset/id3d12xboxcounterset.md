---
author: sdgmiller
title: "ID3D12XboxCounterSet (Interface contents) (Xbox One family)"
description: "Interface for sampling GPU hardware counters."
kindex: ID3D12XboxCounterSet
ms.author: davcook
ms.topic: conceptual
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxCounterSet (Xbox One family)  

Interface for sampling GPU hardware counters.  

## Syntax  
  
```cpp  
class ID3D12XboxCounterSet : public ID3D12DeviceChild  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetCounterDataSizeX](./methods/id3d12xboxcounterset_getcounterdatasizex.md) | Query the required size in bytes for a buffer which will receive counter values. |  
| [RetrieveCounterDataX](./methods/id3d12xboxcounterset_retrievecounterdatax.md) | Instruct the GPU to write previously sampled counter values to a C++ struct. |  
  
  
## Remarks  
  
The Xbox GPU supports a wide variety of hardware counters. This interface represents a collection of hardware counters which can be sampled simultaneously, in a single pass. Such a collection is limited to a certain small number of counters per component of the GPU. Collections which exceed this number must be sampled in multiple passes.

See the [GPUBench](https://aka.ms/gdkdl) GXDK sample for an example of usage.
  
## Requirements  
  
**Header:** d3d12_x.h, d3d12_xs.h
  
**Supported platforms:** Xbox One family  Xbox Series X&#124;S
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


