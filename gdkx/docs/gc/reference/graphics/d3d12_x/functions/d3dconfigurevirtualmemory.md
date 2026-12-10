---
author: sdgmiller
title: "D3DConfigureVirtualMemory (Xbox One family)"
description: "Initializes Graphics memory tracking"
kindex: D3DConfigureVirtualMemory
ms.author: richiem
ms.topic: reference
edited: 01/06/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3DConfigureVirtualMemory (Xbox One family)  

> **Note:**    
> A D3D12 equivalent API for D3DConfigureVirtualMemory will be added soon. 

Reserves memory for and initializes the page tables for tracking graphics memory.  

> **Note:**    
> Note this API may be depreciated in a future version of the Microsoft Gaming SDK in favor of a D3D12 variant.


## Syntax  

```cpp
HRESULT D3DConfigureVirtualMemory(
    _Inout_ D3D11X_VIRTUAL_MEMORY_CONFIGURATION* pVMConfiguration );
)  
```  

### Parameters  

*pVMConfiguration* &nbsp;&nbsp;\_Inout\_  
Type: D3D11X_VIRTUAL_MEMORY_CONFIGURATION*  


A pointer to the virtual memory configuration options to use for initializing graphics memory.


### Return value
Type: HRESULT

| Result | Reason |
| -- | -- |
| S_OK |  The virtual memory system was configured with the given configuration. |
| E_FAIL | The virtual memory system was not configured successfully (i.e. one or more graphics allocations were created before calling this API). |
| E_INVALIDARG | pVMConfiguration is NULL. |

### Remarks

**D3DConfigureVirtualMemory** allows initializing graphics memory tracking before a D3DDevice has been created.  It is only necessary to call this API if your title needs to allocate graphics memory reservations early in startup, before creation of a D3DDevice.

```cpp
D3D11X_VIRTUAL_MEMORY_CONFIGURATION config {0};
// the default when allowing D3D12 to initialize graphics memory page tables
config.PageTableMemory4MBPageCount = 5;  
ThrowIfFailed(D3DConfigureVirtualMemory(&config));
```

## Requirements  

**Header:** d3d11_x.h (included by d3d12_x.h)

Library: Use ****.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

