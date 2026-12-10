---
author: sdgmiller
title: "D3D12XBOX_DISPATCH_RAYS_DESC (Xbox Series consoles)"
description: "Xbox extension for D3D12_DISPATCH_RAYS_DESC"
kindex: D3D12XBOX_DISPATCH_RAYS_DESC
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPATCH_RAYS_DESC (Xbox Series consoles)  

Xbox extension for [D3D12_DISPATCH_RAYS_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_dispatch_rays_desc)

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DISPATCH_RAYS_DESC {  
    D3D12_DISPATCH_RAYS_DESC DispatchArgs;  
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE Scratch;  
    D3D12XBOX_XDXR_STREAM_DESC ExtraOptions;  
} D3D12XBOX_DISPATCH_RAYS_DESC  
```
  
### Members  
  
*DispatchArgs*  
Type: D3D12_DISPATCH_RAYS_DESC  
  
Standard D3D DispatchRays arguments.
  
*Scratch*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_RANGE  
  
Optional scratch override.
  
*ExtraOptions*  
Type: [D3D12XBOX_XDXR_STREAM_DESC](./d3d12xbox_xdxr_stream_desc.md)  
  
Extra options, unused in August GDKs.
  
## Remarks  
  
Example 1 -- an app uses its own memory allocation and has to ensure proper synchronization  

```CPP
D3D12XBOX_DISPATCH_RAYS_DESC dispatchDescX {};
dispatchDescX.DispatchArgs = dispatchDesc;
dispatchDescX.Scratch.StartAddress = m_customStackScratch->GetGPUVirtualAddress();
dispatchDescX.Scratch.SizeInBytes = CUSTOM_SCRATCH_SIZE;
m_commandList->DispatchRaysX(&dispatchDescX);  
```
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


