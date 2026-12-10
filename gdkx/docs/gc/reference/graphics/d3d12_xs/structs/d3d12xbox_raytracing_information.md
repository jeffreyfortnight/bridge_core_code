---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_INFORMATION (Xbox Series consoles)"
description: "Extra information that can be obtained from a finished RTPSO.  "
kindex: D3D12XBOX_RAYTRACING_INFORMATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_INFORMATION (Xbox Series consoles)  

Extra information that can be obtained from a finished RTPSO.

## Syntax  
  
```cpp
union D3D12XBOX_RAYTRACING_INFORMATION
{
    struct
    {
        UINT    SftStackSize;
        UINT    ScratchSize;
        UINT    LastRaysPerDispatch;
        UINT    LastNumDispatches;
    } BaseInfo;

    ID3DBlob* GenericData;
};
```
  
### Members  
  
*SftStackSize*  
Type: UINT  
  
State-Function-Transform stack size in bytes.
  
*ScratchSize*  
Type: UINT  
  
Back-end compiler added scratch size in bytes.
  
*LastRaysPerDispatch*  
Type: UINT  
  
How many rays there were in the last ray dispatch.
  
*LastNumDispatches*  
Type: UINT  
  
How many batches have been processed in the last ray dispatch.

*GenericData*  
Type: ID3DBlob*  

A blob which on return will contain export information about the StateObject when D3D12XBOX_RAYTRACING_INFORMATION_FLAG_GET_EXPORT_TABLE is passed to [ID3D12StateObject::GetInformationX](../interfaces/ID3D12PipelineState/methods/id3d12pipelinestate_getinformationx_xs.md)
  
## Remarks  
  
Mostly for internal use by XDXR.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

