---
author: sdgmiller
title: "D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS (Xbox Series consoles)"
description: "A command signature type used in Mesh Shader execute indirect calls on Xbox.  "
kindex: D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS (Xbox Series consoles)  

A command signature type used in Mesh Shader execute indirect calls on Xbox.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS {  
    UINT ThreadGroupCountX;  
    UINT Reserved0;  
    UINT Reserved1_And_PayloadAddr_39_36;  
    UINT PayloadAddr_35_4;  
} D3D12XBOX_DISPATCH_MESH_X_ARGUMENTS  
```
  
### Members  
  
*ThreadGroupCountX*  
Type: UINT  
  
How many threadgroups of Mesh Shader to launch.
  
*Reserved0*  
Type: UINT  
  
Use a 0.
  
*Reserved1_And_PayloadAddr_39_36*  
Type: UINT  
  
Payload address bits 36 to 39 inclusive.
  
*PayloadAddr_35_4*  
Type: UINT  
  
Payload address bits 4 to 35 inclusive.
  
## Remarks  
  
Only hardware primitive shader (Mesh Shader) can be launched like this. Amplification Shader enabled PSOs will not launch their Amplification Shader stage.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

