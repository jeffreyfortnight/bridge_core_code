---
author: sdgmiller
title: "GetHeapProperties"
description: "Retrieves the properties of the resource heap, for placed and committed resources."
kindex: ID3D12Resource::GetHeapProperties
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12resource-getheapproperties.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Resource::GetHeapProperties


Retrieves the properties of the resource heap, for placed and committed resources.


## Syntax

```cpp
HRESULT GetHeapProperties(
    D3D12_HEAP_PROPERTIES  pHeapProperties,
    D3D12_HEAP_FLAGS  pHeapFlags
)
```

### Parameters
*pHeapProperties [out, optional]*  
Type: D3D12_HEAP_PROPERTIES *

Pointer to a [D3D12_HEAP_PROPERTIES](../../../structs/d3d12_heap_properties_public.md) structure, that on successful completion of the method will contain the resource heap properties.


*pHeapFlags [out, optional]*  
Type: D3D12_HEAP_FLAGS *

Specifies a [D3D12_HEAP_FLAGS](../gc\reference\graphics\d3d12_x\enums/d3d12_heap_flags.md) variable, that on successful completion of the method will contain any miscellaneous heap flags.


### Return value
Type: HRESULT

This method returns one of the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).
If the resource was created as reserved, E_INVALIDARG is returned.


## Remarks

This method only works on placed and committed resources, not on reserved resources.
If the resource was created as reserved, E_INVALIDARG is returned.
The pages could be mapped to none, one, or more heaps.


For more information, refer to [Memory Management in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/memory-management).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)

