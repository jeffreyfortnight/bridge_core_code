---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS9 (Xbox Series consoles)"
description: "Indicates whether various options are supported."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS9
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS9 (Xbox Series consoles)  

Indicates whether or not support exists for mesh shaders, values of *SV_RenderTargetArrayIndex* that are 8 or greater, typed resource 64-bit integer atomics, derivative and derivative-dependent texture sample operations, and the level of support for WaveMMA (wave_matrix) operations.  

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

Indicates whether or not mesh shaders are supported. **true** if supported, otherwise **false**.  

`MeshShaderSupportsFullRangeRenderTargetArrayIndex`  
Type: _Out_ BOOL  

Indicates whether or not values of SV_RenderTargetArrayIndex that are 8 or greater are supported. **true** if supported, otherwise **false**.  

`AtomicInt64OnTypedResourceSupported`  
Type: _Out_ BOOL  

Indicates whether or not typed resource 64-bit integer atomics are supported. **true** if supported, otherwise **false**.  

`AtomicInt64OnGroupSharedSupported`  
Type: _Out_ BOOL  

Indicates whether or not group shared 64-bit integer atomics are supported. **true** if supported, otherwise **false**.  

`DerivativesInMeshAndAmplificationShadersSupported`  
Type: _Out_ BOOL  

Indicates whether or not derivative and derivative-dependent texture sample operations are supported. **true** if supported, otherwise **false**.  

`WaveMMATier`  
Type: _Out_ D3D12_WAVE_MMA_TIER  

Indicates the level of support for WaveMMA (wave_matrix) operations.  

## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

