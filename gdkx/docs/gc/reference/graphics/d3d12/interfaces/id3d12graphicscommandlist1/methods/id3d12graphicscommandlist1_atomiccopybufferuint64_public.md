---
author: sdgmiller
title: "AtomicCopyBufferUINT64"
description: "Atomically copies a primary data element of type UINT64 from one resource to another, along with optional dependent resources."
kindex: ID3D12GraphicsCommandList1::AtomicCopyBufferUINT64
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist1-atomiccopybufferuint64.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList1::AtomicCopyBufferUINT64


Atomically copies a primary data element of type UINT64 from one resource to another, along with optional dependent resources.

These 'dependent resources' are so-named because they depend upon the primary data element to locate them, typically the key element is an address, index, or other handle that refers to one or more the dependent resources indirectly.

This function supports a primary data element of type UINT64 (64bit). A different version of this function, [AtomicCopyBufferUINT](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md), supports a primary data element of type UINT (32bit).


## Syntax

```cpp
void AtomicCopyBufferUINT64(
    ID3D12Resource  pDstBuffer,
    UINT64 DstOffset,
    ID3D12Resource  pSrcBuffer,
    UINT64 SrcOffset,
    UINT Dependencies,
    ID3D12Resource const  ppDependentResources,
    const D3D12_SUBRESOURCE_RANGE_UINT64  pDependentSubresourceRanges
)
```

### Parameters
*pDstBuffer [in]*  
Type: ID3D12Resource *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values?view=vs-2015): <code>_In_</code>

The resource that the UINT64 primary data element is copied into.


*DstOffset*  
Type: UINT64

An offset into the destination resource buffer that specifies where the primary data element is copied into, in bytes. This offset combined with the base address of the resource buffer must result in a memory address that's naturally aligned for UINT64 values.


*pSrcBuffer [in]*  
Type: ID3D12Resource *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_</code>

The resource that the UINT64 primary data element is copied from. This data is typically an address, index, or other handle that shader code can use to locate the most-recent version of latency-sensitive information.


*SrcOffset*  
Type: UINT64

An offset into the source resource buffer that specifies where the primary data element is copied from, in bytes. This offset combined with the base address of the resource buffer must result in a memory address that's naturally aligned for UINT64 values.


*Dependencies*  
Type: UINT

The number of dependent resources.


*ppDependentResources [in]*  
Type: ID3D12Resource *const *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_reads_(Dependencies)</code>

An array of resources that contain the dependent elements of the data payload.


*pDependentSubresourceRanges [in]*  
Type: const D3D12_SUBRESOURCE_RANGE_UINT64 *

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values): <code>_In_reads_(Dependencies)</code>

An array of subresource ranges that specify the dependent elements of the data payload. These elements are completely updated before the primary data element is itself atomically copied. This ensures that the entire operation is logically atomic; that is, the primary data element never refers to an incomplete data payload.


### Return value
Type: void

None.

## Remarks

This method is typically used to update resources for which normal rendering pipeline latency can be detrimental to user experience. For example, an application can compute a view matrix from the latest user input (such as from the sensors of a head-mounted display), and use this function to update and activate this matrix in command lists already dispatched to the GPU to reduce perceived latency between input and rendering.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList1](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


