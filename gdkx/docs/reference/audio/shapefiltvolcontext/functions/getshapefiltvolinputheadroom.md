---
author: M-Stahl
title: "GetShapeFiltVolInputHeadroom"
description: "Gets the input headroom."
kindex: GetShapeFiltVolInputHeadroom
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolInputHeadroom  

Gets the input headroom. 

## Syntax  
  
```cpp
SHAPE_FILTER_HEADROOM GetShapeFiltVolInputHeadroom(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: SHAPE_FILTER_HEADROOM
  
A member of the [SHAPE_FILTER_HEADROOM](../enums/shape_filter_headroom.md) enumeration. 
  
## Remarks 

The state variable filter, by its nature, can create resonances causing intermediate values to exceed 1.0 (or -1.0). To mitigate the issues created by intermediate value saturation, the FLTVOL block has a programmable amount of headroom scaling, which is applied to the incoming signal and then compensated for upon output. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeFiltVolInputHeadroom](./setshapefiltvolinputheadroom.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



