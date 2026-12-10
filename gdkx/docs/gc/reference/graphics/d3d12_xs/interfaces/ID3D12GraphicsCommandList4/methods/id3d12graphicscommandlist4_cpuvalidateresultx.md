---
author: sdgmiller
title: "CpuValidateResultX (Xbox Series consoles)"
description: "This is used by XDXR to verify BVH builds on the CPU side."
kindex: ID3D12GraphicsCommandList4::CpuValidateResultX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList4::CpuValidateResultX (Xbox Series consoles)  

This is used by XDXR to verify BVH builds on the CPU side. It's possible to use this to validate user-built BVHes as well.

## Syntax  
  
```cpp
void CpuValidateResultX(  
         const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC* pDesc  
)  
```  

### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC*  
  
The build structure whose built BVH needs checking.
  
  
### Return value  
Type: void
  
  
## Remarks  
  
Error is reported with OutputDebugString.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList4](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


