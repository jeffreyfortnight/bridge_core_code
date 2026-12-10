---
author: sdgmiller
title: "ResolveQueryData (Xbox One family)"
description: "Extracts data from a query. Works with all heap types: default, upload, and readback."
kindex:
- ID3D12XboxDmaCommandList::ResolveQueryData
- ResolveQueryData
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::ResolveQueryData (Xbox One family)  

Extracts data from a query. Works with all heap types: default, upload, and readback.  

## Syntax  
  
```cpp
void ResolveQueryData(  
         ID3D12QueryHeap* pQueryHeap,  
         D3D12_QUERY_TYPE Type,  
         UINT StartElement,  
         UINT ElementCount,  
         ID3D12Resource* pDestinationBuffer,  
         UINT64 AlignedDestinationBufferOffset  
)  
```  
  
### Parameters  
  
*pQueryHeap* &nbsp;&nbsp;\_In\_  
Type: [ID3D12QueryHeap](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-resolvequerydata)*  
  
A pointer to a **ID3D12QueryHeap** object that contains the queries to resolve.  

*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12_QUERY_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_query_type)  
  
A query type as a **D3D12_QUERY_TYPE** enumeration constant. For compute and copy command lists *Type* must be set to **D3D12_QUERY_TYPE_TIMESTAMP**.

*StartElement* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Specifies the index of the first query to resolve.  

*ElementCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Specifies the number of queries to resolve.

*pDestinationBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*
  
A **ID3D12Resource** destination buffer, which must be in the state **D3D12_RESOURCE_STATE_COPY_DEST**.  

*AlignedDestinationBufferOffset* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
An alignment offset into the destination buffer. Must be a multiple of 8 bytes.  
  
### Return value

Type: void

## Remarks

**ResolveQueryData** performs a batched operation which writes query data into a destination buffer. Query data is written contiguously to the destination buffer, and the parameter.

For more information, [ID3D12GraphicsCommandList::ResolveQueryData](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-resolvequerydata) in the online documentation.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](../../id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[BeginQuery](../gc\reference\graphics\d3d12_x\interfaces\id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md)  
[EndQuery](../gc\reference\graphics\d3d12_x\interfaces\id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md)


