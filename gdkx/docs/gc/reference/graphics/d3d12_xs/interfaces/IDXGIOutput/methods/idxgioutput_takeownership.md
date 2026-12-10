---
author: sdgmiller
title: "TakeOwnership (Xbox Series consoles)"
description: "Takes ownership of an output."
kindex: IDXGIOutput::TakeOwnership
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::TakeOwnership (Xbox Series consoles)  

Takes ownership of an output.    

## Syntax  
  
```cpp
HRESULT TakeOwnership(  
         IUnknown *pDevice,  
         BOOL Exclusive  
)  
```  
  
### Parameters  
  
**pDevice* &nbsp;&nbsp;\_In\_  
Type: IUnknown  
  
This parameter has no effect.  See Remarks.    
  
*Exclusive* &nbsp;&nbsp;  
Type: BOOL  
  
This parameter has no effect.  See Remarks.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK.  
  
## Remarks  
  
[ReleaseOwnership](./idxgioutput_releaseownership.md) and [TakeOwnership](./idxgioutput_takeownership.md) have no effect on Xbox Series X&#124;S.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  

