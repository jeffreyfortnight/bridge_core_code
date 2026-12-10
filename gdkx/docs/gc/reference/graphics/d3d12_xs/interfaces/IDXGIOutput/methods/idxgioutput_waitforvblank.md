---
author: sdgmiller
title: "WaitForVBlank (Xbox Series consoles)"
description: "Halt a thread until the next vertical blank occurs."
kindex: IDXGIOutput::WaitForVBlank
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::WaitForVBlank (Xbox Series consoles)  

Halt a thread until the next vertical blank occurs.    

## Syntax  
  
```cpp
HRESULT WaitForVBlank(  
)  
```  
  
### Parameters  
  
This method has no parameters.
  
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

  
  

