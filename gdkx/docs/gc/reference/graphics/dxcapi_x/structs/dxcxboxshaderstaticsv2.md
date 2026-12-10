---
author: sdgmiller
title: "DxcXboxShaderStaticsV2"
description: "Struct representing extended shader statistics for a precompiled hardware shader stage on Xbox Series."
kindex: DxcXboxShaderStaticsV2
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# DxcXboxShaderStaticsV2  

Struct representing extended shader statistics for a precompiled hardware shader stage on Xbox Series.

## Syntax  
  
```cpp
typedef struct DxcXboxShaderStaticsV2 {  
    uint8_t NumSharedVGPR;  
    uint8_t NumUserSGPR;  
    uint8_t NumSPIVGPR;  
    uint8_t NumSPISGPR;  
    uint8_t GPUSaturationInWaves;  
    float CUOccupancy;  
    float SIMDOccupancy;  
    float SALUSMemUtilization;  
    float VALUUtilization;  
    float VMEMUtilization;  
    float LDSAtomUtilization;  
    float EXPUtilization;  
    float BranchUtilization;  
    float IPCUtilization;  
    RawInstructionStats RawInstStats;  
} DxcXboxShaderStaticsV2  
```
  
### Members  
  
*NumSharedVGPR*  
Type: uint8_t  
  
Shared VGPR is shared between 2 wave32 parts of wave64.
  
*NumUserSGPR*  
Type: uint8_t  
  
Number of reserved SGPR for driver use.
  
*NumSPIVGPR*  
Type: uint8_t  
  
Input VGPR for parameters such as threadID/vertexID.
  
*NumSPISGPR*  
Type: uint8_t  
  
Input SGPR for parameters such as groupID.
  
*GPUSaturationInWaves*  
Type: uint8_t  
  
Alias for occupancy.
  
*CUOccupancy*  
Type: float  
  
Occupancy / MaxWavesPerCU. MaxWavesPerCU is 40 for Xbox One and 80 for Xbox Series.
  
*SIMDOccupancy*  
Type: float  
  
Occupancy / MaxWavesPerEU. MaxWavesPerEU is 10 for Xbox One and 20 for Xbox Series.
  
*SALUSMemUtilization*  
Type: float  
  
Ratio between (SALU cycles + SMem cycles) and total cycles.
  
*VALUUtilization*  
Type: float  
  
Ratio between VALU cycles and total cycles.
  
*VMEMUtilization*  
Type: float  
  
Ratio between VMem cycles and total cycles.
  
*LDSAtomUtilization*  
Type: float  
  
Ratio between LDS cycles and total cycles.
  
*EXPUtilization*  
Type: float  
  
Ratio between EXP cycles and total cycles.
  
*BranchUtilization*  
Type: float  
  
Ratio between branch cycles and total cycles.
  
*IPCUtilization*  
Type: float  
  
Ratio between PC related cycles and total cycles.
  
*RawInstStats*  
Type: [RawInstructionStats](./rawinstructionstats.md)  
  
A tally of different types of instructions in the shader.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  
  
  


