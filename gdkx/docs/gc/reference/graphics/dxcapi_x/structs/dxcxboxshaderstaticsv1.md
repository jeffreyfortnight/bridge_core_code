---
author: sdgmiller
title: "DxcXboxShaderStaticsV1"
description: "Struct representing shader statistics for a precompiled hardware shader stage."
kindex: DxcXboxShaderStaticsV1
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# DxcXboxShaderStaticsV1  

Struct representing shader statistics for a precompiled hardware shader stage.

## Syntax  
  
```cpp
typedef struct DxcXboxShaderStaticsV1 {  
    uint16_t NumVGPR;  
    uint16_t NumSGPR;  
    uint8_t WaveSize;  
    uint8_t Occupancy;  
    uint16_t ThreadGroupWaveCount;  
    uint32_t LDSSizeInBytes;  
    uint32_t PerLaneScratchSizeInBytes;  
} DxcXboxShaderStaticsV1  
```
  
### Members  
  
*NumVGPR*  
Type: uint16_t  
  
The number of vector GPR used per lane. Can limit occupancy.
  
*NumSGPR*  
Type: uint16_t  
  
The number of scalar GPR used across all lanes in the wave. Can limit occupancy on Xbox One.
  
*WaveSize*  
Type: uint8_t  
  
The number of lanes per wave. Either 32 or 64.
  
*Occupancy*  
Type: uint8_t  
  
The theoretical maximum number of waves that can run on a compute unit based on register and LDS usage.
  
*ThreadGroupWaveCount*  
Type: uint16_t  
  
For compute shaders, it is the number of waves needed to run all threads declared in `numthreads`. For all others, it is 1.
  
*LDSSizeInBytes*  
Type: uint32_t  
  
The amount of LDS used per lane. Can limit occupancy.
  
*PerLaneScratchSizeInBytes*  
Type: uint32_t  
  
The amount of scratch memory used per lane.
  
## Remarks  
  
Basic set of statistics about a precompiled hardware shader stage.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  

