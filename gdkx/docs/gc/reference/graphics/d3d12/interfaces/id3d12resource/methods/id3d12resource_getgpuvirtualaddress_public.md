---
author: sdgmiller
title: "GetGPUVirtualAddress"
description: "This method returns the GPU virtual address of a buffer resource."
kindex: ID3D12Resource::GetGPUVirtualAddress
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12resource-getgpuvirtualaddress.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Resource::GetGPUVirtualAddress


This method returns the GPU virtual address of a buffer resource.




## Syntax

```cpp
D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress(
)
```

### Parameters
### Return value
Type: D3D12_GPU_VIRTUAL_ADDRESS

This method returns the GPU virtual address.
D3D12_GPU_VIRTUAL_ADDRESS is a typedef'd synonym of UINT64.


## Remarks

This method is only useful for buffer resources, it will return zero for all texture resources.

For more information on the use of GPU virtual addresses, refer to [Indirect Drawing](https://learn.microsoft.com/windows/desktop/direct3d12/indirect-drawing).



#### Examples

The [D3D1211on12](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12Resource::GetGPUVirtualAddress</b> as follows:



```cpp
// Initialize the vertex buffer view.
m_vertexBufferView.BufferLocation = m_vertexBuffer->GetGPUVirtualAddress();
m_vertexBufferView.StrideInBytes = sizeof(Vertex);
m_vertexBufferView.SizeInBytes = vertexBufferSize;

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).

<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)

