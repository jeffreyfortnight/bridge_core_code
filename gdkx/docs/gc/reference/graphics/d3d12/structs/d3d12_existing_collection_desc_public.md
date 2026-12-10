---
author: sdgmiller
title: "D3D12_EXISTING_COLLECTION_DESC (Xbox Series consoles)"
description: "A state subobject describing an existing collection that can be included in a state object."
kindex: D3D12_EXISTING_COLLECTION_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_existing_collection_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_EXISTING_COLLECTION_DESC (Xbox Series consoles)  


A state subobject describing an existing collection that can be included in a state object.



## Syntax

```cpp
typedef struct D3D12_EXISTING_COLLECTION_DESC
{
    ID3D12StateObject  pExistingCollection;
    UINT NumExports;
    D3D12_EXPORT_DESC  pExports;
} D3D12_EXISTING_COLLECTION_DESC
```

### Members
*pExistingCollection*  
Type: ID3D12StateObject *

The collection to include in a state object.   The enclosing state object holds a reference to the existing collection.


*NumExports*  
Type: UINT

Size of the <i>pExports</i> array.  If 0, all of the collection's exports get exported.



#### pExports

Optional exports array.  For more information, see [D3D12_EXPORT_DESC](./d3d12_export_desc_public.md).


*pExports*  
Type: D3D12_EXPORT_DESC *

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

