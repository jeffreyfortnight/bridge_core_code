---
author: sdgmiller
title: "GetShader"
description: "Retrieves the hardware shader at the specified index."
kindex: IDxcXboxContainer::GetShader
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxContainer::GetShader  

Retrieves the hardware shader at the specified index.

## Syntax  
  
```cpp
HRESULT GetShader(  
         UINT32 uIndex,  
         REFIID riid,  
         LPVOID *ppv  
)  
```  
  
### Parameters  
  
*uIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The index at which to query the shader. Must be smaller than the value returned from `IDxcXboxContainer::GetNumShaders`.
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
The globally unique identifier (GUID) for the hardware shader interface, `IDxcXboxHwShader`.

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the resource, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:
  
**ppv* &nbsp;&nbsp;\_Out\_  
Type: LPVOID  
  
The hardware shader.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
Use this method to retrieve the hardware shader at the specified index.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxContainer](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxContainer/idxcxboxcontainer.md)

  
  

