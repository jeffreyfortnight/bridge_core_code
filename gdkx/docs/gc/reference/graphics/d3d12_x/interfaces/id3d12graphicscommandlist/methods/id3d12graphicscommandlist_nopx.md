---
author: sdgmiller
title: "NopX (Xbox One family)"
description: "Adds a specified number of bytes of no-operation padding to the current Command List."
kindex:
- ID3D12GraphicsCommandList::NopX
- NopX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::NopX (Xbox One family)  

Adds a specified number of bytes of no-operation padding to the current command List.  

## Syntax  
  
```cpp
void NopX(  
         UINT SizeBytes  
)  
```  
  
### Parameters  
  
*SizeBytes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Specifies the amount of padding, in bytes. Must be a multiple of 4, more than zero, and less than 64 KB.  
  
### Return value

Type: void
  
## Remarks  
  
This API is intended primarily for use with [ExecuteIndirectBundleX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) to Build-Your-Own-Bundles. It can be used to align the command buffer data for CPU or GPU efficiency, or to allow embedded metadata in the command buffer stream that the GPU will ignore. There can be some minor overhead incurred when used in this manner since the GPU command processor reads the command buffer at 0.5 DWORDs per clock.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[CreateCommandListX](../../id3d12device/methods/id3d12device_createcommandlistx.md)


