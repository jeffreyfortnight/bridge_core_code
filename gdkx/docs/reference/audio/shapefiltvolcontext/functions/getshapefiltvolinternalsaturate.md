---
author: M-Stahl
title: "GetShapeFiltVolInternalSaturate"
description: "Gets the internal saturation flag."
kindex: GetShapeFiltVolInternalSaturate
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolInternalSaturate  

Gets the internal saturation flag. 

## Syntax  
  
```cpp
bool GetShapeFiltVolInternalSaturate(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: bool
  
The internal saturation flag. True if saturated.   
  
## Remarks

The internal saturation flag indicates whether saturation occurred in the State Variable filter during processing. 

To specify headroom for internally created resonances and overflow, use the [SetShapeFiltVolInputHeadroom](./setshapefiltvolinputheadroom.md) function. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
   
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



