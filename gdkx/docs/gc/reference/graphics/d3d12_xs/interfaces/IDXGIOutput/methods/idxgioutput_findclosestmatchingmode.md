---
author: sdgmiller
title: "FindClosestMatchingMode (Xbox Series consoles)"
description: "Finds the display mode that most closely matches the requested display mode."
kindex: IDXGIOutput::FindClosestMatchingMode
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::FindClosestMatchingMode (Xbox Series consoles)  

Finds the display mode that most closely matches the requested display mode.

## Syntax  
  
```cpp
HRESULT FindClosestMatchingMode(  
         const DXGI_MODE_DESC *pModeToMatch,  
         DXGI_MODE_DESC *pClosestMatch,  
         IUnknown* pConcernedDevice  
)  
```  
  
### Parameters  
  
**pModeToMatch* &nbsp;&nbsp;\_In\_  
Type: [DXGI_MODE_DESC](../../../structs/dxgi_mode_desc.md)  
  
**pClosestMatch* &nbsp;&nbsp;\_Out\_  
Type: [DXGI_MODE_DESC](../../../structs/dxgi_mode_desc.md)  
  
*pConcernedDevice* &nbsp;&nbsp;\_In\_opt\_  
Type: IUnknown*   
  
### Return value  
Type: HRESULT
  
Returns DXGI_ERROR_UNSUPPORTED.  
  
## Remarks  
  
This method is not supported on Xbox Series X&#124;S.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

