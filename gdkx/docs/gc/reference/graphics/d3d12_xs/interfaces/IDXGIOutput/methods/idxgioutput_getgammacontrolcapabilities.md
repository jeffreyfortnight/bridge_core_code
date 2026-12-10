---
author: sdgmiller
title: "GetGammaControlCapabilities (Xbox Series consoles)"
description: "Gets a description of the gamma-control capabilities."
kindex: IDXGIOutput::GetGammaControlCapabilities
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetGammaControlCapabilities (Xbox Series consoles)  

Gets a description of the gamma-control capabilities.    

## Syntax  
  
```cpp
HRESULT GetGammaControlCapabilities(  
         DXGI_GAMMA_CONTROL_CAPABILITIES *pGammaCaps  
)  
```  
  
### Parameters  
  
**pGammaCaps* &nbsp;&nbsp;\_Out\_  
Type: DXGI_GAMMA_CONTROL_CAPABILITIES  
  
A pointer to a description of the gamma-control capabilities.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK on success or E_INVALIDARG when called with invalid parameters.
  
## Remarks  
  
For info about using gamma correction, see [Using gamma correction](https://learn.microsoft.com/windows/win32/api/dxgi/nf-dxgi-idxgioutput-getgammacontrol).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

