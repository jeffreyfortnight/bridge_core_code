---
author: sdgmiller
title: "D3D12XBOX_XDXR_STREAM_DESC (Xbox Series consoles)"
description: "A stream of tokenized options for adding and removing extensions without changing the API."
kindex: D3D12XBOX_XDXR_STREAM_DESC
ms.author: scotmi
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_XDXR_STREAM_DESC (Xbox Series consoles)  

A stream of tokenized options that allows adding and removing extensions without changing the API.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_XDXR_STREAM_DESC {  
    SIZE_T SizeInBytes;  
    const void* pXdxrStreamDesc;  
} D3D12XBOX_XDXR_STREAM_DESC  
```
  
### Members  
  
*SizeInBytes*  
Type: SIZE_T  
  
Size in bytes.
  
*pXdxrStreamDesc*  
Type: const void*  
  
Pointer to the stream of descs.
  
## Remarks  
  
See the examples of usage in [BuildRaytracingAccelerationStructureBatched2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_buildraytracingaccelerationstructurebatched2x.md).


  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

