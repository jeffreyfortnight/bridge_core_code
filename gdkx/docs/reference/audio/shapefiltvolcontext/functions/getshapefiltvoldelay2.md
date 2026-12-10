---
author: M-Stahl
title: "GetShapeFiltVolDelay2"
description: "Gets the low-pass delay."
kindex: GetShapeFiltVolDelay2
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolDelay2  

Gets the low-pass delay. 

## Syntax  
  
```cpp
float GetShapeFiltVolDelay2(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value
Type: float
  
The low-pass delay. 

## Remarks 

This function gets the current value of the low-pass delay from the specified [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

To get the band-pass delay, use the [GetShapeFiltVolDelay1](./getshapefiltvoldelay1.md) function. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



