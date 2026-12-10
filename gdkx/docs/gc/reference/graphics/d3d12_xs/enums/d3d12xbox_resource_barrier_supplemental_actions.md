---
author: sdgmiller
title: "D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS (Xbox Series consoles)"
description: "A summary union of all decompression and wait actions performed on behalf of the list of barriers provided to ResourceBarrierX"
kindex: D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS (Xbox Series consoles)  

A summary union of all decompression and wait actions performed on behalf of the list of barriers provided to [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md).

## Syntax  
  
```cpp
typedef enum D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS  : UINT32  
{  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_NONE = 0,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_COLOR = 0x0001,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_DEPTH = 0x0002,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_STENCIL = 0x0004,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_DEPTH_STENCIL = 0x0006,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_PROPAGATE_COLOR_CLEAR = 0x0008,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_GATHER_COLOR_FMASK = 0x0010,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_ELIMINATE_DCC = 0x0020,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_WAIT_FOR_DISPLAY = 0x1000,  
    D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_WAIT_FOR_RESOURCE = 0x2000,  
} D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTIONS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_NONE | No supplemental actions were performed. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_COLOR | Coverage values in gathered FMask(s) were used to expand color samples for each pixel out into all sample positions for color resource(s). |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_DEPTH | Depth decompression was performed on one or more resources. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_STENCIL | Stencil decompression was performed on one or more resources. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_EXPAND_DEPTH_STENCIL | Depth and stencil decompression was performed on one or more resources. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_PROPAGATE_COLOR_CLEAR | Fast color clear values were propagated to color resource regions unmodified by rendering (aka 'fast clear eliminate'). |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_GATHER_COLOR_FMASK | FMasks from one or more color resources were decompressed (which gathered the bit planes that constituted a group of FMask fragment pointers into contiguous bit values for each sample: to enable a shader to fetch from the FMask, and to determine the multisample indices to be used in fetching the fragment colors for compressed texture reads). |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_DECOMPRESS_ELIMINATE_DCC | Delta Color Compression (DCC) was removed from one or more resources. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_WAIT_FOR_DISPLAY | One or more waits was performed on swap resource(s) transitioning into a write state to ensure they are not queued for presentation or being scanned out by the display. |  
| D3D12XBOX_RESOURCE_BARRIER_SUPPLEMENTAL_ACTION_WAIT_FOR_RESOURCE | One or more waits was performed on resource(s) involved in transitions using the *D3D12_RESOURCE_BARRIER_FLAG_END_ONLY* flag. |  
  
## Remarks  
  
The summary actions provide a report on how a set of barrriers translate into decompression and wait actions.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

