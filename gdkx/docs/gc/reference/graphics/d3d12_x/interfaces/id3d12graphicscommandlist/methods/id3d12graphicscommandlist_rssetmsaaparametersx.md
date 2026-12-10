---
author: sdgmiller
title: "RSSetMSAAParametersX (Xbox One family)"
description: "Sets the Render Stage multisampling antialiasing (MSAA) parameters."
kindex:
- ID3D12GraphicsCommandList::RSSetMSAAParametersX
- RSSetMSAAParametersX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::RSSetMSAAParametersX (Xbox One family)  

Sets the Render Stage Multisampling Antialiasing (MSAA) parameters.  

## Syntax  
  
```cpp
void RSSetMSAAParametersX(  
         const D3D12XBOX_MSAA_SAMPLE_LOCATIONS* pSampleLocations,  
         const D3D12XBOX_MSAA_CENTROID_PRIORITIES* pCentroidPriorities,  
         const D3D12XBOX_MSAA_PARAMETERS* pMSAAParameters  
)  
```  
  
### Parameters  
  
*pSampleLocations* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_MSAA_SAMPLE_LOCATIONS*](../../../structs/d3d12xbox_msaa_sample_locations.md)  
  
A pointer to an MSAA Sample Locations structure that describes the sample locations to set.  

*pCentroidPriorities* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_MSAA_CENTROID_PRIORITIES*](../../../structs/d3d12xbox_msaa_centroid_priorities.md)  
  
A pointer to an MSAA Centroid Priorities structure that describes the centroid priorities to set.  

*pMSAAParameters* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_MSAA_PARAMETERS*](../../../structs/d3d12xbox_msaa_parameters.md)  
  
A pointer to an MSAA parameters structure that describes the parameters to set.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[GetDefaultMSAAParametersX](../../id3d12device/methods/id3d12device_getdefaultmsaaparametersx.md)

