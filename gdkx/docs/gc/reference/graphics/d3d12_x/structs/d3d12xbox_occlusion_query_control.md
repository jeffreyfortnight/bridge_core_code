---
author: sdgmiller
title: "D3D12XBOX_OCCLUSION_QUERY_CONTROL (Xbox One family)"
description: "Settings for ID3D12GraphicsCommandList::SetOcclusionQueryControlX."
kindex: D3D12XBOX_OCCLUSION_QUERY_CONTROL
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_OCCLUSION_QUERY_CONTROL (Xbox One family)  

Settings for ID3D12GraphicsCommandList::SetOcclusionQueryControlX.  

## Syntax  

```cpp
typedef struct D3D12XBOX_OCCLUSION_QUERY_CONTROL {  
    UINT  : 1;  
    BOOL EnablePerfectOcclusionQueries : 3;  
    UINT SampleCountLog2 : 4;  
    UINT EnableZPass : 4;  
    UINT EnableZFail : 4;  
    UINT EnableSFail : 4;  
    UINT EnableDepthBoundsFail : 4;  
    UINT EnableEvenSlices : 4;  
    UINT EnableOddSlices : 4;  
} D3D12XBOX_OCCLUSION_QUERY_CONTROL  
```

### Members  

*EnablePerfectOcclusionQueries*  
Type: BOOL  

If set to TRUE, disables no-op culling in the GPU to obtain perfect results for occlusion counts.

*SampleCountLog2*  
Type: UINT  

Log2 of the sample count.  

*EnableZPass*  
Type: UINT  

Enables the counting of samples that pass the depth test.  

*EnableZFail*  
Type: UINT  

Enables the counting of samples that fail the depth test.  

*EnableSFail*  
Type: UINT  

Enables the counting of samples that fail the stencil test.  

*EnableDepthBoundsFail*  
Type: UINT  

Enables the counting of samples that fail the depth bounds test.  

*EnableEvenSlices*  
Type: UINT  

Enables the counting of even slices.  

*EnableOddSlices*  
Type: UINT  

Enables the counting of odd slices.  

## Remarks  

This structure is passed into [ID3D12GraphicsCommandList::SetOcclusionQueryControlX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).   

## Requirements  

**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


