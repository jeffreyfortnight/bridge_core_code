---
author: sdgmiller
title: "ID3D12Debug (Interface contents) (Xbox One family)"
description: "A debug interface controls the debug settings and validates pipeline state. It can only be used if the debug layer is turned on."
kindex: ID3D12Debug
ms.author: mattbron
ms.topic: conceptual
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Debug (Xbox One family)  

A debug interface controls the debug settings and validates pipeline state. It can only be used if the debug layer is turned on.

## Syntax  
  
```cpp  
class ID3D12Debug : public IGraphicsUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [SetProcessDebugFlags](./methods/id3d12debug_setprocessdebugflags.md) | Sets the options to be used to debug a process. |  
  

## Remarks  
  
On Xbox One, this interface contains only the Xbox One extension methods documented here.

The flags set by [SetProcessDebugFlags](./methods/id3d12debug_setprocessdebugflags.md) can be overwritten when you use [D3D12XboxCreateDevice](../../functions/d3d12xboxcreatedevice.md) to create a device.

For platforms other than Xbox One, see [ID3D12Debug](https://learn.microsoft.com/windows/win32/api/d3d12sdklayers/nn-d3d12sdklayers-id3d12debug).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Debug](../gc\reference\graphics\d3d12_x\interfaces\id3d12debug\methods/id3d12debug_setprocessdebugflags.md)


