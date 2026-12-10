---
author: M-Stahl
title: "GetShapeFiltVolTimestamp"
description: "Gets the time stamp of a FLTVOL context."
kindex: GetShapeFiltVolTimestamp
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolTimestamp  

Gets the time stamp of a FLTVOL context. 

## Syntax  
  
```cpp
UINT32 GetShapeFiltVolTimestamp(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: UINT32
  
The time stamp. 
  
## Remarks  
  
The time stamp is a counter that indicates the order in which each block is processed. At the beginning of each flowgraph, the time stamp is reset to zero. 

The time stamp is set on a context when the processing has been completed and the context is write-enabled. 
 
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[Overview of SHAPE](../features\console\audio\overviews/shape-overview.md)  
[SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



