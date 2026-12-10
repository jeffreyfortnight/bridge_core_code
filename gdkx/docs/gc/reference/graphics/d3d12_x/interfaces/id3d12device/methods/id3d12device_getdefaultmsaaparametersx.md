---
author: sdgmiller
title: "GetDefaultMSAAParametersX (Xbox One family)"
description: "Gets the default multisampling antialiasing (MSAA) parameters."
kindex:
- ID3D12Device::GetDefaultMSAAParametersX
- GetDefaultMSAAParametersX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::GetDefaultMSAAParametersX (Xbox One family)  

Gets the default multisampling antialiasing (MSAA) parameters.

## Syntax  
  
```cpp
HRESULT GetDefaultMSAAParametersX(  
         const DXGI_SAMPLE_DESC* pDesc,  
         D3D12XBOX_MSAA_SAMPLE_LOCATIONS* pSampleLocations,  
         D3D12XBOX_MSAA_CENTROID_PRIORITIES* pCentroidPriorities,  
         D3D12XBOX_MSAA_PARAMETERS* pMSAAParameters  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [DXGI_SAMPLE_DESC](https://learn.microsoft.com/windows/win32/api/dxgicommon/ns-dxgicommon-dxgi_sample_desc)*  
  
A pointer to a **DXGI_SAMPLE_DESC** structure that specifies the intended quality and number of samples. Based on this information, appropriate defaults are placed in *pSampleLocations*, *pCentroidProperties*, and *pMSAAParameters* (if a non-null address is passed in to these parameters) when the function returns.  

*pSampleLocations* &nbsp;&nbsp;\_Inout\_opt\_  
Type: [D3D12XBOX_MSAA_SAMPLE_LOCATIONS*](../../../structs/d3d12xbox_msaa_sample_locations.md)  
  
A pointer to a **D3D12XBOX_MSAA_SAMPLE_LOCATIONS** structure where the default MSAA sample locations based on the information in *pDesc* are placed. To indicate that the default MSAA sample locations are not wanted, set this pointer to null.  

*pCentroidPriorities* &nbsp;&nbsp;\_Inout\_opt\_  
Type: [D3D12XBOX_MSAA_CENTROID_PRIORITIES*](../../../structs/d3d12xbox_msaa_centroid_priorities.md)  
  
A pointer to a **D3D12XBOX_MSAA_CENTROID_PRIORITIES** structure where the default MSAA centroid properties based on the information in *pDesc* are placed. To indicate that the default MSAA centroid properties are not wanted, set this pointer to null.  

*pMSAAParameters* &nbsp;&nbsp;\_Inout\_opt\_  
Type: [D3D12XBOX_MSAA_PARAMETERS*](../../../structs/d3d12xbox_msaa_parameters.md)  
  
A pointer to a **D3D12XBOX_MSAA_PARAMETERS** structure where the default MSAA parameters based on the information in *pDesc* are placed. To indicate that the default MSAA parameters are not wanted, set this pointer to null.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).

## Remarks

**DXGI_SAMPLE_DESC** is defined in dxgicommon.h. You can use the equivalent [XG_SAMPLE_DESC](../gc\reference\graphics\xg__NR\structs/xg_sample_desc.md), instead. **XG_SAMPLE_DESC** is defined in xg.h.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[RSSetMSAAParametersX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_rssetmsaaparametersx.md)


