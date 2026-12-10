---
author: hanbyang
title: "Recompile"
description: "Recompile an XDXR PDB"
kindex:
- Recompile
- IXdxrPdbRecompiler::Recompile
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
permissioned-type: secret
---

# IXdxrPdbRecompiler::Recompile  

Recompile an XDXR PDB

## Syntax  
  
```cpp
HRESULT Recompile(  
         const DxcBuffer *pRootPDB,  
         const DxcBuffer *pLibraryDxils,  
         UINT uNumLibraryDxils,  
         REFIID riid,  
         LPVOID* ppv  
)  
```  
  
### Parameters  
  
**pRootPDB* &nbsp;&nbsp;\_In\_  
Type: DxcBuffer  
  
The PDB to be recompiled.
  
**pLibraryDxils* &nbsp;&nbsp;\_In\_  
Type: DxcBuffer  
  
List of DXIL libraries to use for recompiling the PDB.
  
*uNumLibraryDxils* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of libraries to recmpile.
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  

The globally unique identifier (GUID) for the shader compilation status, `IDxcOperationResult` or `IDxcResult`.

To retrieve the [REFIID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/bbde795f-5398-42d8-9f59-3613da03c318) (or GUID) of the interface to the resource, use the [__uuidof()](https://learn.microsoft.com/cpp/cpp/uuidof-operator?view=vs-2019) macro. For example, to get the GUID of the interface to a command list, do the following:
  
  
*ppv* &nbsp;&nbsp;\_Out\_  
Type: LPVOID*  
  
The compilation result.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IXdxrPdbRecompiler](../gc\reference\graphics\dxcapi_x\interfaces\IXdxrPdbRecompiler/ixdxrpdbrecompiler.md)
  
  

