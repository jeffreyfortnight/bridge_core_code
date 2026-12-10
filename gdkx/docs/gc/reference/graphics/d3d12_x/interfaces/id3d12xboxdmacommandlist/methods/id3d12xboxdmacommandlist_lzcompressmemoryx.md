---
author: sdgmiller
title: "LZCompressMemoryX (Xbox One family)"
description: "Compresses memory to the LZ format."
kindex:
- ID3D12XboxDmaCommandList::LZCompressMemoryX
- LZCompressMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::LZCompressMemoryX (Xbox One family)  

Compresses memory to the LZ format.  

## Syntax  
  
```cpp
HRESULT LZCompressMemoryX(  
         D3D12_GPU_VIRTUAL_ADDRESS CompressedDestination,  
         D3D12_GPU_VIRTUAL_ADDRESS DecompressedSource,  
         UINT64 SourceSizeBytes  
)  
```  
  
### Parameters  
  
*CompressedDestination* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The destination address at which the compressed data is to be placed. Must be in graphics memory and 4-byte aligned.  

*DecompressedSource* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The address of the non-compressed source. Must be in graphics memory and 4-byte aligned. The maximum size of the memory pointed to by this parameter is 4 MB.  

*SourceSizeBytes* &nbsp;&nbsp;  
Type: UINT64  
  
The size of the non-compressed source, in bytes.  
  
### Return value

Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[LZDecompressMemoryX](../gc\reference\graphics\d3d12_x\interfaces\id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md)


