---
author: M-Stahl
title: "SHAPE_FILTER_HEADROOM"
description: "Headroom values for the state variable filter."
kindex: SHAPE_FILTER_HEADROOM
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FILTER_HEADROOM  

Headroom values for the state variable filter. 

## Syntax  
  
```cpp
enum SHAPE_FILTER_HEADROOM    
{  
    SHAPE_FILTER_HEADROOM_0_DB,  
    SHAPE_FILTER_HEADROOM_6_DB,  
    SHAPE_FILTER_HEADROOM_12_DB,  
    SHAPE_FILTER_HEADROOM_18_DB  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_FILTER_HEADROOM_0_DB | 0 dB |  
| SHAPE_FILTER_HEADROOM_6_DB | 6 dB |  
| SHAPE_FILTER_HEADROOM_12_DB | 12 dB |  
| SHAPE_FILTER_HEADROOM_18_DB | 18 dB |  
  
## Remarks 

This enumeration is used in the [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) structure. It is also used by the [GetShapeFiltVolInputHeadroom](../functions/getshapefiltvolinputheadroom.md) and [SetShapeFiltVolInputHeadroom](../functions/setshapefiltvolinputheadroom.md) functions. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



