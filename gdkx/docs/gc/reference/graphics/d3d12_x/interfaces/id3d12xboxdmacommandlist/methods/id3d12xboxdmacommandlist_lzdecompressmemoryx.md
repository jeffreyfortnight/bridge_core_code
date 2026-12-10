---
author: sdgmiller
title: "LZDecompressMemoryX (Xbox One family)"
description: "Decompresses memory from the LZ format."
kindex:
- ID3D12XboxDmaCommandList::LZDecompressMemoryX
- LZDecompressMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::LZDecompressMemoryX (Xbox One family)  

Decompresses memory from the LZ format.  

## Syntax  
  
```cpp
HRESULT LZDecompressMemoryX(  
         D3D12_GPU_VIRTUAL_ADDRESS DecompressedDestination,  
         D3D12_GPU_VIRTUAL_ADDRESS CompressedSource,  
         UINT64 SourceSizeBytes  
)  
```  
  
### Parameters  
  
*DecompressedDestination* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The destination address at which the decompressed data is to be placed. The destination must be in graphics memory and 4-byte aligned.  

*CompressedSource* &nbsp;&nbsp;  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)
  
The address of the compressed source. The source must be in graphics memory and 4-byte aligned. The maximum size of the memory pointed to by this parameter is 4 MB.  

*SourceSizeBytes* &nbsp;&nbsp;  
Type: UINT64  
  
The size of the compressed source, in bytes.  
  
### Return value

Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[LZCompressMemoryX](./id3d12xboxdmacommandlist_lzcompressmemoryx.md)

