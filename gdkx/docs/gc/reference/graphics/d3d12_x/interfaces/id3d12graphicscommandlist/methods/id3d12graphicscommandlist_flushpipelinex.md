---
author: sdgmiller
title: "FlushPipelineX (Xbox One family)"
description: "Flushes the specified segment of the pipeline."
kindex:
- ID3D12GraphicsCommandList::FlushPipelineX
- FlushPipelineX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::FlushPipelineX (Xbox One family)  

Flushes the specified segment of the pipeline.  

## Syntax  
  
```cpp
void FlushPipelineX(  
         D3D12XBOX_FLUSH Flags,  
         D3D12_GPU_VIRTUAL_ADDRESS BaseAddress,  
         SIZE_T SizeInBytes  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_FLUSH](../../../enums/d3d12xbox_flush.md)  
  
Bitwise-OR combination of **D3D12XBOX_FLUSH** flags that specify how to perform the flush operation.  

*BaseAddress* &nbsp;&nbsp;\_In\_  
[D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
Base address of the segment of the pipeline to flush. If this value is **null**, the entire pipeline is flushed.  

*SizeInBytes* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
Size, in bytes, of the pipeline segment pointed to by the *BaseAddress* parameter.
  
### Return value

Type: void

## Requirements  
  
**Header:** d3d12_x.h
  
***Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[D3D12GetFlushFromResourceBarrierActionsX](../../../functions/d3d12getflushfromresourcebarrieractionsx.md)

