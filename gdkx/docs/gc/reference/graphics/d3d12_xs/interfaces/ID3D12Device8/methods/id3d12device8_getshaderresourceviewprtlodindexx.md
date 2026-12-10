---
author: sdgmiller
title: "GetShaderResourceViewPRTLODIndexX (Xbox Series consoles)"
description: "Returns the PRT LOD counter ID associated with this shader resource view, if PRT LOD tracking is enabled."
kindex: ID3D12Device8::GetShaderResourceViewPRTLODIndexX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::GetShaderResourceViewPRTLODIndexX (Xbox Series consoles)  

Returns the PRT LOD counter ID associated with this shader resource view, if PRT LOD tracking is enabled.

## Syntax  
  
```cpp
UINT GetShaderResourceViewPRTLODIndexX(  
         D3D12_CPU_DESCRIPTOR_HANDLE Descriptor  
)  
```  
  
### Parameters  
  
*Descriptor* &nbsp;&nbsp;\_In\_  
Type: D3D12_CPU_DESCRIPTOR_HANDLE
  
Pointer to a valid shader resource view descriptor.
    
### Return value  
Type: UINT
  
If PRT LOD tracking is enabled for this descriptor, the 0-255 counter ID value will be returned.  If PRT LOD tracking is not enabled for this descriptor, or the descriptor is invalid, a value of -1 will be returned.
  
## Remarks  
All shader resource view descriptors have PRT LOD tracking disabled by default.  To enable PRT LOD tracking, use the [ID3D12Device8::SetShaderResourceViewPRTLODIndexX](./id3d12device8_setshaderresourceviewprtlodindexx.md) API.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device8::SetShaderResourceViewPRTLODIndexX](./id3d12device8_setshaderresourceviewprtlodindexx.md)  
[ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../../ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md)  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

