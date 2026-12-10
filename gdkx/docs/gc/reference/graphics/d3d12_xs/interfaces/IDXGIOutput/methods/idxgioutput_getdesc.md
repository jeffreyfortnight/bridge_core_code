---
author: sdgmiller
title: "IDXGIOutput::GetDesc (Xbox Series consoles)"
description: "Get a description of the output."
kindex: IDXGIOutput::GetDesc
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetDesc (Xbox Series consoles)  

Get a description of the output.    

## Syntax  
  
```cpp
HRESULT GetDesc(  
         DXGI_OUTPUT_DESC *pDesc  
)  
```  
  
### Parameters  
  
**pDesc* &nbsp;&nbsp;\_Out\_  
Type: DXGI_OUTPUT_DESC  
  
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

  
  

