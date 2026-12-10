---
author: M-Stahl
title: "GetShapeSrcTimestamp"
description: "Gets the time stamp of an SRC context."
kindex: GetShapeSrcTimestamp
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcTimestamp  

Gets the time stamp of a Sample Rate Convertor (SRC) context. 

## Syntax  
  
```cpp
UINT32 GetShapeSrcTimestamp(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;  
Type: SHAPE_SRC_CONTEXT* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: UINT32
  
The time stamp.  
  
## Remarks 
  
The time stamp is a counter that indicates the order in which every block is processed. At the beginning of each flowgraph, the time stamp is reset to zero. 

The time stamp is set on a context when the processing has been completed and the context is write-enabled. 

For more information on flowgraphs, see [Flowgraphs](acp-overview.md#ID4EVB). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  


