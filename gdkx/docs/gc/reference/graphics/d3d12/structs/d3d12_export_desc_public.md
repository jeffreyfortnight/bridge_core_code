---
author: sdgmiller
title: "D3D12_EXPORT_DESC (Xbox Series consoles)"
description: "Describes an export from a state subobject such as a DXIL library or a collection state object."
kindex: D3D12_EXPORT_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_export_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_EXPORT_DESC (Xbox Series consoles)  


Describes an export from a state subobject such as a DXIL library or a collection state object.



## Syntax

```cpp
typedef struct D3D12_EXPORT_DESC
{
    LPCWSTR Name;
    LPCWSTR ExportToRename;
    D3D12_EXPORT_FLAGS Flags;
} D3D12_EXPORT_DESC
```

### Members
*Name*  
Type: LPCWSTR

The name to be exported.  If the name refers to a function that is overloaded, a modified version of the name (e.g. encoding function parameter information  in name string) can be provided to disambiguate which overload to use.  The modified name for a function can be retrieved using HLSL compiler reflection.

If the <i>ExportToRename</i> field is non-null, <i>Name</i> refers to the new name to use for it when exported.  In this case <i>Name</i> must be the unmodified name, whereas <i>ExportToRename</i> can be either a modified or unmodified name.  A given internal name may be exported multiple times with different renames (and/or not renamed).


*ExportToRename*  
Type: LPCWSTR

If non-null, this is the name of an export to use but then rename when exported.



#### Flags

The flags to apply to the export.


*Flags*  
Type: D3D12_EXPORT_FLAGS



## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles