---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_INFORMATION_EXPORT (Xbox Series consoles)"
description: "Reserved for internal use."
kindex: D3D12XBOX_RAYTRACING_INFORMATION_EXPORT
ms.author: nicomay
ms.topic: reference-internal
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_INFORMATION_EXPORT (Xbox Series consoles)  

Reserved for internal use.    

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RAYTRACING_INFORMATION_EXPORT {  
    const wchar_t* pExportName;  
    UINT ShaderId[8];  
    UINT SftStackSizeBytesPerLane;  
    UINT ScratchSizeDwordsPerLane;  
    UINT Reserved[2];  
    UINT16 NumVGPRs;  
    UINT16 NumSGPRs;  
} D3D12XBOX_RAYTRACING_INFORMATION_EXPORT  
```
  
### Members  
  
*pExportName*  
Type: const wchar_t*  
  
Reserved for internal use.  
  
*ShaderId*  
Type: UINT[8]  
  
Reserved for internal use.  
  
*SftStackSizeBytesPerLane*  
Type: UINT  
  
Reserved for internal use.  
  
*ScratchSizeDwordsPerLane*  
Type: UINT  
  
Reserved for internal use.  
  
*Reserved*  
Type: UINT[2]  
  
Reserved for internal use.  
  
*NumVGPRs*  
Type: UINT16  
  
Reserved for internal use.  
  
*NumSGPRs*  
Type: UINT16  
  
Reserved for internal use.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

