---
author: sdgmiller
title: "SetPerfectOcclusionQueriesX (Xbox One family)"
description: "Obtains the perfect sample counts, and overrides the HiStencil state."
kindex:
- ID3D12GraphicsCommandList::SetPerfectOcclusionQueriesX
- SetPerfectOcclusionQueriesX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetPerfectOcclusionQueriesX (Xbox One family)  

Obtains the perfect sample counts, and overrides the HiStencil state.  

## Syntax  
  
```cpp
void SetPerfectOcclusionQueriesX(  
         BOOL PerfectOcclusionQueries  
)  
```  
  
### Parameters  
  
*PerfectOcclusionQueries* &nbsp;&nbsp;  
Type: BOOL  
  
Set to *true* to specify that occlusion queries obtain perfect sample counts and to override the HiStencil state.  
  
### Return value

Type: void
  
## Remarks  
  
Occlusion queries don't automatically disable GPU performance optimization to obtain perfect sample counts. **SetPerfectOcclusionQueriesX** disables GPU performance optimization to allow for the collection of perfect sample counts.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

