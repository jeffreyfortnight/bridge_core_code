---
author: sdgmiller
title: "DispatchMesh (Xbox Series consoles)"
description: "Launches either the Mesh Shader or the Amplification Shader if it is present."
kindex: ID3D12GraphicsCommandList6::DispatchMesh
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::DispatchMesh (Xbox Series consoles)  

Launches either the Mesh Shader or the Amplification Shader if it is present.

## Syntax  
  
```cpp
void DispatchMesh(  
         UINT ThreadGroupCountX,  
         UINT ThreadGroupCountY,  
         UINT ThreadGroupCountZ  
)  
```  
  
### Parameters  
  
*ThreadGroupCountX* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Number of Amplification Shader or Mesh Shader threadgroups to launch
  
*ThreadGroupCountY* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Must be 1 on Xbox
  
*ThreadGroupCountZ* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Must be 1 on Xbox
  
  
### Return value  
Type: void
  
## Remarks  
  
Due to the CPU state shadowing for the PSO of this type and the way it's using a mix of Compute and Primitive Shaders, this API has a number of limitations currently, as listed below
1. Can't be used in a bundle
2. PSOs with Amplification Shader can't be used in an Execute Indirect (PSOs that only use Mesh Shaders can be used in an Execute Indirect with a D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH_X token type)
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)
[https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html](https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html)

  
  

