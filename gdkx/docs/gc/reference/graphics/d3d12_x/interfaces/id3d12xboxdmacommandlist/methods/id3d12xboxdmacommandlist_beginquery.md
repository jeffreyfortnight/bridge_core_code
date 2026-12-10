---
author: sdgmiller
title: "BeginQuery (Xbox One family)"
description: "Starts a query running."
kindex:
- ID3D12XboxDmaCommandList::BeginQuery
- BeginQuery
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::BeginQuery (Xbox One family)  

Starts a query running.  

## Syntax  
  
```cpp
void BeginQuery(  
         ID3D12QueryHeap* pQueryHeap,  
         D3D12_QUERY_TYPE Type,  
         UINT Index  
)  
```  
  
### Parameters  
  
*pQueryHeap* &nbsp;&nbsp;\_In\_  
Type: [ID3D12QueryHeap](https://learn.microsoft.com/windows/win32/api/d3d12/nn-d3d12-id3d12queryheap)*  
  
The **ID3D12QueryHeap** containing the query.

*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12_QUERY_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_query_type)  
  
The type query to run.  

*Index* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The index of the query within the query heap.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)  
[EndQuery](../gc\reference\graphics\d3d12_x\interfaces\id3d12xboxdmacommandlist/id3d12xboxdmacommandlist.md)


