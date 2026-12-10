---
author: sdgmiller
title: "JPEGDecodeMemoryX (Xbox One family)"
description: "Decodes a JPEG resource."
kindex:
- ID3D12XboxDmaCommandList::JPEGDecodeMemoryX
- JPEGDecodeMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::JPEGDecodeMemoryX (Xbox One family)  

Decodes a JPEG resource.  

## Syntax  

```cpp
HRESULT JPEGDecodeMemoryX(  
         const D3D12_TEXTURE_COPY_LOCATION *pDst,  
         UINT DstX,  
         UINT DstY,  
         UINT DstZ,  
         D3D12_GPU_VIRTUAL_ADDRESS Source,  
         UINT64 SourceSizeBytes  
)  
```  

### Parameters  

**pDst* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TEXTURE_COPY_LOCATION](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_texture_copy_location)  

A pointer to an [ID3D12Resource](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12resource) instance that identifies the destination resource.  

*DstX* &nbsp;&nbsp;  
Type: UINT  

The x-coordinate of the destination.  

*DstY* &nbsp;&nbsp;  
Type: UINT  

The y-coordinate of the destination.  

*DstZ* &nbsp;&nbsp;  
Type: UINT  

The z-coordinate of the destination.  

*Source* &nbsp;&nbsp;  
Type: Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)

The source buffer as a virtual address within a GPU-accessible memory allocation

A virtual address within a GPU-accessible memory allocation that points to the source buffer.

*SourceSizeBytes* &nbsp;&nbsp;  
Type: UINT64  

The size of the JPEG resource, in bytes.  

### Return value

Type: HRESULT

Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  

## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)

