---
author: sdgmiller
title: "RSSetShadingRateX (Xbox Series consoles)"
description: "An extension method that allows fully taking control over VRS hardware."
kindex: ID3D12GraphicsCommandList5::RSSetShadingRateX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList5::RSSetShadingRateX (Xbox Series consoles)  

An extension method that allows fully taking control over VRS hardware.

## Syntax  
  
```cpp
void RSSetShadingRateX(  
         const D3D12XBOX_SHADING_RATE_SETTINGS* shadingRateSettings  
)  
```  
  
### Parameters  
  
*shadingRateSettings* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS*](../../../structs/d3d12xbox_shading_rate_settings.md)  
  
Parameters to set.
  
  
### Return value  
Type: void
  
## Remarks  
  
Note that the effect of this API will be reset at the beginning of each command list.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList5](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


