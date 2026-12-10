---
author: sdgmiller
title: "D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG (Xbox One family)"
description: "Flags for controlling which samples to count, such as whether to count the samples that passed or failed the depth or stencil test."
kindex: D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG (Xbox One family)  

Flags for controlling which samples to count, such as whether to count the samples that passed or failed the depth or stencil test.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG  : UINT  
{  
    D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_PASS = 0x1,  
    D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_FAIL = 0x2,  
    D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_STENCIL_FAIL = 0x4,  
    D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_BOUNDS_FAIL = 0x8,  
} D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_FLAG  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_PASS | Count the samples that passed the depth test. |  
| D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_FAIL | Count the samples that failed the depth test. |  
| D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_STENCIL_FAIL | Count the samples that failed the stencil test. |  
| D3D12XBOX_OCCLUSION_QUERY_CONTROL_COUNT_DEPTH_BOUNDS_FAIL | Count the samples that failed the depth bounds test. |  
  
## Remarks  
  
This enumeration is not currently used by any method.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

