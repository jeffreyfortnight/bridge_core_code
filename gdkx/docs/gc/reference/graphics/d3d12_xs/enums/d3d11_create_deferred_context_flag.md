---
author: sdgmiller
title: "D3D11_CREATE_DEFERRED_CONTEXT_FLAG (Xbox Series consoles)"
description: "Specifies flags that identify the usage of a deferred context."
kindex: D3D11_CREATE_DEFERRED_CONTEXT_FLAG
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---


# D3D11_CREATE_DEFERRED_CONTEXT_FLAG (Xbox Series consoles)  

Specifies flags that identify the usage of a deferred context.    

## Syntax  
  
```cpp
typedef enum D3D11_CREATE_DEFERRED_CONTEXT_FLAG    
{  
    D3D11_CREATE_DEFERRED_CONTEXT_LONG_LIFE_COMMAND_LISTS = 0x10000,  
    D3D11_CREATE_DEFERRED_CONTEXT_DRAW_BUNDLES = 0x20000,  
    D3D11_CREATE_DEFERRED_CONTEXT_TITLE_MANAGED_COMMAND_LIST_OBJECT_LIFETIMES = 0x40000,  
    D3D11_CREATE_DEFERRED_CONTEXT_FAST_SEMANTICS = 0x80000,  
} D3D11_CREATE_DEFERRED_CONTEXT_FLAG  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D11_CREATE_DEFERRED_CONTEXT_LONG_LIFE_COMMAND_LISTS | The deferred context records long-lived command lists. |  
| D3D11_CREATE_DEFERRED_CONTEXT_DRAW_BUNDLES | The deferred context records command lists that should be tracked by instrumented builds for future frame captures. |  
| D3D11_CREATE_DEFERRED_CONTEXT_TITLE_MANAGED_COMMAND_LIST_OBJECT_LIFETIMES | The deferred context records command lists for which the reference counts and object lifetimes are managed by the title. |  
| D3D11_CREATE_DEFERRED_CONTEXT_FAST_SEMANTICS | The deferred context records command lists that use fast semantics. |  
  
## Remarks  
  
D3D11_CREATE_DEFERRED_CONTEXT_FLAG values are specified in the `ContextFlags` parameter of the [ID3D11Device::CreateDeferredContext](https://learn.microsoft.com/windows/win32/api/d3d11/nf-d3d11-id3d11device-createdeferredcontext) method.    
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

