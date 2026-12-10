---
author: sdgmiller
title: "D3D12_INDEX_BUFFER_STRIP_CUT_VALUE (Xbox One family)"
description: "When the triangle strip primitive topology is used, vertex positions are interpreted as vertices of a continuous triangle strip. The special index value, called the cut index value, represents the desire to have a discontinuity in the strip."
kindex: D3D12_INDEX_BUFFER_STRIP_CUT_VALUE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_INDEX_BUFFER_STRIP_CUT_VALUE (Xbox One family)  

Specifies the supported cut values for vertex positions in the triangle strip primitive topology.

## Syntax  
  
```cpp
typedef enum D3D12_INDEX_BUFFER_STRIP_CUT_VALUE
{  
    D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED = 0,  
    D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_0xFFFF = 1,  
    D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_0xFFFFFFFF = 2  
} D3D12_INDEX_BUFFER_STRIP_CUT_VALUE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED | Indicates that there's no cut value. |  
| D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_0xFFFF | Indicates that 0xFFFF should be used as the cut value. |  
| D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_0xFFFFFFFF | Indicates that 0xFFFFFFFF should be used as the cut value. |  
  
## Remarks

When the triangle strip primitive topology is used, vertex positions are interpreted as vertices of a continuous triangle "strip". The special index value, called the cut index value, represents the desire to have a discontinuity in the strip.

The following methods and structures use this enumeration:

* [IBStripCutValueCb](https://learn.microsoft.com/windows/desktop/direct3d12/id3dx12pipelineparsercallbacks-ibstripcutvaluecb) method
* [D3D12_GRAPHICS_PIPELINE_STATE_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_graphics_pipeline_state_desc) structure
* [CD3DX12_PIPELINE_STATE_STREAM_PARSE_HELPER](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-pipeline-state-stream-parse-helper) structure

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

