---
author: M-Stahl
title: "GetShapeEqCompTimestamp"
description: "Gets the time stamp of an EQComp context."
kindex: GetShapeEqCompTimestamp
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeEqCompTimestamp  

Gets the time stamp of an EQComp context.  

## Syntax  
  
```cpp
UINT32 GetShapeEqCompTimestamp(  
         const SHAPE_EQCOMP_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_EQCOMP_CONTEXT*](../structs/shape_eqcomp_context.md)  
  
Pointer to a SHAPE_EQCOMP_CONTEXT structure.  
  
### Return value
Type: UINT32
  
The time stamp.  
  
## Remarks  
  
The time stamp is a counter that indicates the order in which every block is processed. At the beginning of each flowgraph, the time stamp is reset to zero.  

The time stamp is set on a context when the processing has been completed and the context is write-enabled.  
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[Overview of SHAPE](../features\console\audio\overviews/shape-overview.md)  
[SHAPE_EQCOMP_CONTEXT](../structs/shape_eqcomp_context.md)  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



