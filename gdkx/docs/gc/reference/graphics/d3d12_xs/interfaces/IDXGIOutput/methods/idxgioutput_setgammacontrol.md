---
author: sdgmiller
title: "SetGammaControl (Xbox Series consoles)"
description: "Sets the gamma controls."
kindex: IDXGIOutput::SetGammaControl
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::SetGammaControl (Xbox Series consoles)  

Sets the gamma controls.    

## Syntax  
  
```cpp
HRESULT SetGammaControl(  
         const DXGI_GAMMA_CONTROL *pArray  
)  
```  
  
### Parameters  
  
**pArray* &nbsp;&nbsp;\_In\_  
Type: DXGI_GAMMA_CONTROL  
  
A pointer to a DXGI_GAMMA_CONTROL structure that describes the gamma curve to set.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK on success or E_INVALIDARG when called with invalid parameters.
  
## Remarks  
  
This is a legacy DXGI API and is not supported in the GDK.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
 
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

