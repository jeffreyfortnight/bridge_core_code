---
author: sdgmiller
title: "GetGammaControl (Xbox Series consoles)"
description: "Gets the gamma control settings."
kindex: IDXGIOutput::GetGammaControl
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetGammaControl (Xbox Series consoles)  

Gets the gamma control settings.    

## Syntax  
  
```cpp
HRESULT GetGammaControl(  
         DXGI_GAMMA_CONTROL *pArray  
)  
```  
  
### Parameters  
  
**pArray* &nbsp;&nbsp;\_Out\_  
Type: DXGI_GAMMA_CONTROL  
  
An array of gamma control settings.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK on success or E_INVALIDARG when called with invalid parameters.
  
## Remarks  
  
This is a legacy DXGI API and is not supported in the Microsoft Game Development Kit (GDK).    
  
## Requirements  
  
**Header:** d3d12_xs.h   
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

