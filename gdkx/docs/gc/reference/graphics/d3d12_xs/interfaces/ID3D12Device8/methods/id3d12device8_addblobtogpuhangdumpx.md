---
author: sdgmiller
title: "AddBlobToGpuHangDumpX (Xbox Series consoles)"
description: "Adds a memory blob and metadata to the hang dump (.hix) file. Call this function only from the D3D12XBOX_HANGBEGINCALLBACK function when the GPU is hung."
kindex: ID3D12Device8::AddBlobToGpuHangDumpX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# AddBlobToGpuHangDumpX (Xbox Series consoles)  

Adds a memory blob and metadata to the hang dump (.hix) file. Call this function only from the [D3D12XBOX_HANGBEGINCALLBACK](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_sethangcallbacksx.md) function when the GPU is hung.  

## Syntax  

```cpp
HRESULT AddBlobToGpuHangDumpX(
  D3D12_GPU_VIRTUAL_ADDRESS Address,
  UINT SizeBytes,
  UINT64 Metadata
)
```
  
### Parameters  
  
*Address*  
Type: D3D12_GPU_VIRTUAL_ADDRESS \_In\_  
  
The GPU virtual address at which to add the blob.  
  
*SizeBytes*  
Type: UINT \_In\_  
  
The size of the blob to add, in bytes.  
  
*Metadata*  
Type: UINT64 \_In\_  
  
The user-defined metadata to associate with the blob.  
  
### Return value  
Type: HRESULT  
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues). A descriptive error message is also displayed with the validated driver.  
  
## Remarks  
Titles can call this API multiple times from the [D3D12XBOX_HANGBEGINCALLBACK](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_sethangcallbacksx.md) function to add multiple blobs to the hang dump. Passing unique metadata for each blob helps identifying them easily during the offline hang analysis. Titles can reclaim the blob memory after calling this API. A limit of 2 MB is enforced on the total sizes of blobs plus metadata.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)  
[Hang Investigation for Xbox (HIX)](https://learn.microsoft.com/gaming/gdk/_content/gc/tools-console/xbox-tools-and-apis/hix/hix)


