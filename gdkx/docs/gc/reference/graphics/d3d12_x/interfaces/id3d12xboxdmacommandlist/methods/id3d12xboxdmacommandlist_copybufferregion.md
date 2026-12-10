---
author: sdgmiller
title: "CopyBufferRegion (Xbox One family)"
description: "Copies a region of a buffer from one resource to another."
kindex:
- ID3D12XboxDmaCommandList::CopyBufferRegion
- CopyBufferRegion
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::CopyBufferRegion (Xbox One family)  

Copies a region of a buffer from one resource to another.  

## Syntax  
  
```cpp
void CopyBufferRegion(  
         ID3D12Resource* pDstBuffer,  
         UINT64 DstOffset,  
         ID3D12Resource* pSrcBuffer,  
         UINT64 SrcOffset,  
         UINT64 NumBytes  
)  
```  
  
### Parameters  
  
*pDstBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*
  
A pointer toThe destination resource.  

*DstOffset* &nbsp;&nbsp;  
Type: UINT64  
  
A UINT64 offset, in bytes, into the destination resource.

*pSrcBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  
  
A pointer to the source resource.

*SrcOffset* &nbsp;&nbsp;  
Type: UINT64  
  
Specifies a UINT64 offset, in bytes, into the source resource, to start the copy from.  

*NumBytes* &nbsp;&nbsp;  
Type: UINT64  
  
The number of bytes to copy.  
  
### Return value

Type: void

## Remarks

Use [CopyResource](./id3d12xboxdmacommandlist_copyresource.md) to copy entire resource. Use **CopyBufferRegion** to copy regions of a resource.

For additional information, see [CopyResource](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copybufferregion).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)
[CopyTextureRegionX](../../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregionx.md)  
[CopyTextureRegion](../gc\reference\graphics\d3d12_x\interfaces\id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md)


