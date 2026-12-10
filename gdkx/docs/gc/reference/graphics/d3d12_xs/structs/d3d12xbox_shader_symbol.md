---
author: sdgmiller
title: "D3D12XBOX_SHADER_SYMBOL (Xbox Series consoles)"
description: "A single function in a compute shader.  "
kindex: D3D12XBOX_SHADER_SYMBOL
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADER_SYMBOL (Xbox Series consoles)  

A single function in a compute shader.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADER_SYMBOL {  
    const char* pFunctionName;  
    UINT FunctionOffset;  
    UINT ScratchPerWaveInUnitsOf256DW : 16;
    UINT ScratchPerLaneInDW : 16;
    UINT LDSDwordsPerThreadgroup : 16;
    UINT Reserved            : 16;
    UINT NumVGPRs : 9;  
    UINT HasIndirectCalls : 1;  
    UINT EntryPoint : 1;  
    UINT NumSGPRs : 8;  
} D3D12XBOX_SHADER_SYMBOL  
```
  
### Members  
  
*pFunctionName*  
Type: const char*  
  
Function name from HLSL
  
*FunctionOffset*  
Type: UINT  
  
Offset of the function entry point from the shader base
  
*ScratchPerWaveInUnitsOf256DW*  
Type: UINT  
  
The number of 1K chunks this function needs for scratch

*ScratchPerLaneInDW*  
Type: UINT  
  
The number of DWORDs of scratch required per lane  

*LDSDwordsPerThreadgroup*  
Type: UINT  
  
The number of DWORDs of LDS needed by this function

*Reserved*  
Type: UINT  
  
Reserved for future use.  
  
*NumVGPRs*  
Type: UINT  
  
How many VGPRs this function uses
  
*HasIndirectCalls*  
Type: UINT  
  
Does this function have indirect calls
  
*EntryPoint*  
Type: UINT  
  
Is this function the shader's entry point
  
*NumSGPRs*  
Type: UINT  
  
Number of SGPRs used by this function
  
## Remarks  
  
Used by XDXR to perform RTPSO linking
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

