---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS9 (Xbox One family)"
description: "Indicates the level of support that the adapter provides for mesh shader pipeline stats, mesh shader full range render target array index, atomic Int64 on typed resources, atomic Int64 on group shared, derivative in mesh and amplification shaders, and WaveMMA."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS9
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS9 (Xbox One family)  

Indicates the level of support that the adapter provides for mesh shader pipeline stats, mesh shader full range render target array index, atomic Int64 on typed resources, atomic Int64 on group shared, derivative in mesh and amplification shaders, and WaveMMA.    

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_D3D12_OPTIONS9 {
  _Out_ BOOL MeshShaderPipelineStatsSupported;
  _Out_ BOOL MeshShaderSupportsFullRangeRenderTargetArrayIndex;
  _Out_ BOOL AtomicInt64OnTypedResourceSupported;
  _Out_ BOOL AtomicInt64OnGroupSharedSupported;
  _Out_ BOOL DerivativesInMeshAndAmplificationShadersSupported;
  _Out_ D3D12_WAVE_MMA_TIER WaveMMATier;
}
```

## Members  

`MeshShaderPipelineStatsSupported`  
Type: _Out_ BOOL  

Indicates whether or not mesh shaders are supported; `true` if supported, otherwise `false`.  

`MeshShaderSupportsFullRangeRenderTargetArrayIndex`  
Type: _Out_ BOOL  

Indicates whether or not values of *SV_RenderTargetArrayIndex* that are 8 or greater are supported; `true` if supported, otherwise `false`.  

`AtomicInt64OnTypedResourceSupported`  
Type: _Out_ BOOL  

Indicates whether or not typed resource 64-bit integer atomics are supported; `true` if supported, otherwise `false`.  

`AtomicInt64OnGroupSharedSupported`  
Type: _Out_ BOOL  

Atomic operations on 64-bit integers residing in Group Shared Memory are supported; `true` if supported, otherwise `false`. 

`DerivativesInMeshAndAmplificationShadersSupported`  
Type: _Out_ BOOL  

Indicates whether or not typed resource 64-bit integer atomics are supported; `true` if supported, otherwise `false`.  

`WaveMMATier`  
Type: _Out_ D3D12_WAVE_MMA_TIER  

Indicates whether or not derivative and derivative-dependent texture sample operations are supported; `true` if supported, otherwise `false`.  

## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

