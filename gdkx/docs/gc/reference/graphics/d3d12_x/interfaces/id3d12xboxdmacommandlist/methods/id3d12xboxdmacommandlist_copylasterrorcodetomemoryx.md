---
author: sdgmiller
title: "CopyLastErrorCodeToMemoryX (Xbox One family)"
description: "Copies the last error code to memory."
kindex:
- ID3D12XboxDmaCommandList::CopyLastErrorCodeToMemoryX
- CopyLastErrorCodeToMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::CopyLastErrorCodeToMemoryX (Xbox One family)  

Copies the last error code to memory.  

## Syntax  
  
```cpp
void CopyLastErrorCodeToMemoryX(  
         D3D12_GPU_VIRTUAL_ADDRESS Destination  
)  
```  
  
### Parameters  
  
*Destination* &nbsp;&nbsp;\_In\_  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The memory location at which to write the error code. The content at that memory location will be one member of the [D3D12_MESSAGE_ID](https://learn.microsoft.com/windows/win32/api/d3d12sdklayers/ne-d3d12sdklayers-d3d12_message_id) enumeration.  
  
### Return value

Type: void
  
## Remarks  
  

  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)
  

