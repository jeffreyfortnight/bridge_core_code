---
author: sdgmiller
title: "DispatchRaysX (Xbox Series consoles)"
description: "Extensible version of DispatchRays. The working memory set can be supplied by the user."
kindex: ID3D12GraphicsCommandList6::DispatchRaysX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::DispatchRaysX (Xbox Series consoles)  

Extensible version of DispatchRays. The working memory set can be supplied by the user.

## Syntax  
  
```cpp
void DispatchRaysX(  
         const D3D12XBOX_DISPATCH_RAYS_DESC* pDesc  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DISPATCH_RAYS_DESC*](../../../structs/d3d12xbox_dispatch_rays_desc.md)  
  
Internally DispatchRays uses a driver allocation for the DXR stack and it automatically synchronizes access to that memory. DispatchRaysX allows the title to specify its own memory allocation and size. The driver will resize the internal raytracing Dispatch accordingly.  
  
### Return value  
Type: void
  
## Remarks  
  
Example 1 -- an app uses its own memory allocation and has to ensure proper synchronization  

```CPP
D3D12XBOX_DISPATCH_RAYS_DESC dispatchDescX {};
dispatchDescX.DispatchArgs = dispatchDesc;
dispatchDescX.Scratch.StartAddress = m_customStackScratch->GetGPUVirtualAddress();
dispatchDescX.Scratch.SizeInBytes = CUSTOM_SCRATCH_SIZE;
m_commandList->DispatchRaysX(&dispatchDescX);  
```

Sizing of the scratch memory can be done approximately, for example the driver uses the same sized scratch for all dispatches (it just varies the nubmer of waves in flight), or it can be sized appropriately. Note that there are some performance implications for extremely tight scratch spaces due to the occupancy reduction. If a more precise calculation is needed then GetInformationX can be used to query it.  

Example 2 -- using GetInformationX to query the amount of scratch needed per wave  

```CPP
D3D12XBOX_RAYTRACING_INFORMATION stats {};
ComPtr<ID3D12StateObjectProperties> stateObjectProperties;
auto& ref = ComPtr<ID3D12StateObject>(pRTPSO);
ThrowIfFailed(ref.As(&stateObjectProperties));
stateObjectProperties->GetInformationX(0, &stats);  
```

Inside the "stats" structure there is a field called ScratchSize which is the number of bytes of scratch required per lane. Scratch is allocated in blocks of 1024B so to get the safe allocation for one wave, we need to compute ScratchSize * 32 (XDXR always runs wave 32 internally) and round it up to 1KB.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

