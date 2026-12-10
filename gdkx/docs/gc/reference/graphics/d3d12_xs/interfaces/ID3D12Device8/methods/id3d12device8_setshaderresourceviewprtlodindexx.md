---
author: sdgmiller
title: "SetShaderResourceViewPRTLODIndexX (Xbox Series consoles)"
description: "Sets and enables the PRT LOD counter ID associated with this shader resource view, or disables PRT LOD tracking for this shader resource view."
kindex: ID3D12Device8::SetShaderResourceViewPRTLODIndexX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::SetShaderResourceViewPRTLODIndexX (Xbox Series consoles)  

Sets and enables the PRT LOD counter ID associated with this shader resource view, or disables PRT LOD tracking for this shader resource view.

## Syntax  
  
```cpp
void SetShaderResourceViewPRTLODIndexX(  
    _In_ D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor,
    _In_ UINT Index  
)  
```  
  
### Parameters  
  
*DestDescriptor* &nbsp;&nbsp;\_In\_  
Type: D3D12_CPU_DESCRIPTOR_HANDLE
  
Pointer to a valid shader resource view descriptor. The descriptor will be modified by this API.
  
*Index* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Use a counter ID value of 0-255 to enable PRT LOD tracking for this descriptor. Use a larger value (such as -1) to disable PRT LOD tracking for this descriptor.
    
## Remarks  
Up to 256 descriptors can be tracked simultaneously by the PRT LOD hardware.

Note that this API updates the shader resource view descriptor immediately, without any synchronization.  It is the title's repsonsibility to properly synchronize descriptor updates with any in-flight GPU work.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device8::GetShaderResourceViewPRTLODIndexX](./id3d12device8_getshaderresourceviewprtlodindexx.md)  
[ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md)  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

