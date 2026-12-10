---
author: sdgmiller
title: "D3D12XBOX_DISPATCH_ARGUMENTS (Xbox One family)"
description: "Arguments to a call to the compute pipeline."
kindex: D3D12XBOX_DISPATCH_ARGUMENTS
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPATCH_ARGUMENTS (Xbox One family)  

Specifies arguments that are used to a call to the compute pipeline.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DISPATCH_ARGUMENTS {  
    UINT ThreadGroupCountX;  
    UINT ThreadGroupCountY;  
    UINT ThreadGroupCountZ;  
    D3D12XBOX_DISPATCH_FLAGS Flags;  
} D3D12XBOX_DISPATCH_ARGUMENTS  
```
  
### Members  
  
*ThreadGroupCountX*  
Type: UINT  
  
The counts of thread groups in the x direction.
  
*ThreadGroupCountY*  
Type: UINT  
  
The thread group count in the y direction.  
  
*ThreadGroupCountZ*  
Type: UINT  
  
The thread group count in the z direction.  
  
*Flags*  
Type: [D3D12XBOX_DISPATCH_FLAGS](../enums/d3d12xbox_dispatch_flags.md)  
  
Flags for controlling [DispatchX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

