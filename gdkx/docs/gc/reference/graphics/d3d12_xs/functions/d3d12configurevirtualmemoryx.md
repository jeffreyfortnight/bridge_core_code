---
author: sdgmiller
title: "D3D12ConfigureVirtualMemoryX (Xbox Series consoles)"
description: "Reserves memory for and initializes the page tables for tracking graphics memory."
kindex: D3D12ConfigureVirtualMemoryX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12ConfigureVirtualMemoryX (Xbox Series consoles)  

Reserves memory for and initializes the page tables for tracking graphics memory.

## Syntax  
  
```cpp
HRESULT D3D12ConfigureVirtualMemoryX(  
         D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION* pVMConfiguration  
)  
```  
  
### Parameters  
  
*pVMConfiguration* &nbsp;&nbsp;\_Inout\_  
Type: [D3D12XBOX_VIRTUAL_MEMORY_CONFIGURATION*](../structs/d3d12xbox_virtual_memory_configuration.md)  
  
A pointer to the virtual memory configuration options to use for initializing graphics memory.    
  
### Return value
Type: HRESULT
  
| Result | Reason |
| --- | --- |
| S_OK | The virtual memory system was configured with the given configuration. |
| E_FAIL | The virtual memory system was not configured successfully (i.e. the D3D12 device was created before calling this API). |
| E_INVALIDARG | pVMConfiguration is NULL. |

## Remarks  
  
D3D12ConfigureVirtualMemoryX allows initializing graphics memory tracking before an ID3D12Device has been created. It is only necessary to call this API if your title needs to allocate graphics memory reservations early in startup, before creation of an ID3D12Device, or if your title wishes to use a non-standard virtual memory configuration that uses more or less GPU page table memory than the default amount (20 MB).
  
## Requirements  
  
**Header:** d3d12_xs.h    
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

