---
author: sdgmiller
title: "D3D12_DISPATCH_RAYS_DESC (Xbox Series consoles)"
description: "Describes the properties of a ray dispatch operation initiated with a call to ID3D12GraphicsCommandList4::DispatchRays."
kindex: D3D12_DISPATCH_RAYS_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dispatch_rays_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DISPATCH_RAYS_DESC (Xbox Series consoles)  


Describes the properties of a ray dispatch operation initiated with a call to [ID3D12GraphicsCommandList4::DispatchRays](../interfaces/id3d12graphicscommandlist4/methods/id3d12graphicscommandlist4_dispatchrays_public.md).



## Syntax

```cpp
typedef struct D3D12_DISPATCH_RAYS_DESC
{
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE RayGenerationShaderRecord;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE MissShaderTable;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE HitGroupTable;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE CallableShaderTable;
    UINT Width;
    UINT Height;
    UINT Depth;
} D3D12_DISPATCH_RAYS_DESC
```

### Members
*RayGenerationShaderRecord*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_RANGE

The shader record for the ray generation shader to use.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).

The address must be aligned to 64 bytes, defined as [D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), and in the range [0...4096] bytes.


*MissShaderTable*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE

The shader table for miss shaders.

The stride is record stride, and must be aligned to 32 bytes, defined as [D3D12_RAYTRACING_SHADER_RECORD_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), and in the range [0...4096] bytes. 0 is allowed.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).

The address must be aligned to 64 bytes, defined as [D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).


*HitGroupTable*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE

The shader table for hit groups.

The stride is record stride, and must be aligned to 32 bytes, defined as [D3D12_RAYTRACING_SHADER_RECORD_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants), and in the range [0...4096] bytes. 0 is allowed.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).

The address must be aligned to 64 bytes, defined as [D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).


*CallableShaderTable*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE

The shader table for callable shaders.

The stride is record stride, and must be aligned to 32 bytes, defined as [D3D12_RAYTRACING_SHADER_RECORD_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants). 0 is allowed.

The memory pointed to must be in state [D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE](../../d3d12_x/enums/d3d12_resource_states.md).

The address must be aligned to 64 bytes, defined as [D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).


*Width*  
Type: UINT

The width of the generation shader thread grid.


*Height*  
Type: UINT

The height of the generation shader thread grid.


*Depth*  
Type: UINT

The depth of the generation shader thread grid.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
