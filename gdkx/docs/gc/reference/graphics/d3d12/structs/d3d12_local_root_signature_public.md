---
author: sdgmiller
title: "D3D12_LOCAL_ROOT_SIGNATURE"
description: "Defines a local root signature state subobject that will be used with associated shaders."
kindex: D3D12_LOCAL_ROOT_SIGNATURE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_local_root_signature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_LOCAL_ROOT_SIGNATURE


Defines a local root signature state subobject that will be used with associated shaders.



## Syntax

```cpp
typedef struct D3D12_LOCAL_ROOT_SIGNATURE
{
    ID3D12RootSignature  pLocalRootSignature;
} D3D12_LOCAL_ROOT_SIGNATURE
```

### Members
*pLocalRootSignature*  
Type: ID3D12RootSignature *

The root signature that will function as a local root signature.  A state object holds a reference to this signature.


## Remarks

The presence of this subobject in a state object is optional.  The combination of global and/or local root signatures associated with any given shader function must define all resource bindings declared by the shader (with no overlap across global and local root signatures).

If any given function in a call graph (not counting calls across shader tables) is associated with a particular local root signature, any other functions in the graph must either be associated with the same local root signature or none, and the shader entry (the root of the call graph) must be associated with the local root signature.  This is due to the fact that the set of code reachable from a given shader entry gets invoked from a shader identifier in a shader record, where a single set of local root arguments apply.  Of course different shaders can use different local root signatures (or none), as their shader identifiers will be in different shader records.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family