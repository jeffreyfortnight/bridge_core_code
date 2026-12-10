---
author: sdgmiller
title: "D3D12XboxEnableMemoryProfiling (Xbox One family)"
description: "Enables memory profiling."
kindex: D3D12XboxEnableMemoryProfiling
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxEnableMemoryProfiling (Xbox One family)  

Enables memory profiling.

> **Note:**    
> This function is deprecated and should not be used in any new code.

## Syntax  
  
```cpp
HRESULT D3D12XboxEnableMemoryProfiling(  
         UINT64* pIndex,  
         UINT64 Count,  
         UINT64* pBuffer  
)  
```  
  
### Parameters  
  
*pIndex* &nbsp;&nbsp;  
Type: UINT64*  

Reserved for internal use.

*Count* &nbsp;&nbsp;  
Type: UINT64  

Reserved for internal use.  

*pBuffer* &nbsp;&nbsp;  
Type: UINT64*  

Reserved for internal use.  

### Return value

Type: HRESULT
  
An HRESULT return value.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

