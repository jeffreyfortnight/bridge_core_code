---
author: M-Stahl
title: "SetShapeFiltVolMode"
description: "Sets the mode of the state variable filter."
kindex: SetShapeFiltVolMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeFiltVolMode  

Sets the mode of the state variable filter. 

## Syntax  
  
```cpp
HRESULT SetShapeFiltVolMode(  
         SHAPE_FILTVOL_CONTEXT* context,  
         SHAPE_FILTER_MODE ShapeFilterMode  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

*ShapeFilterMode* &nbsp;&nbsp;  
Type: [SHAPE_FILTER_MODE](../enums/shape_filter_mode.md) 
  
A member of the [SHAPE_FILTER_MODE](../enums/shape_filter_mode.md) enumeration. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code. 

## Remarks 

The Filter/Volume (FLTVOL) block is implemented as a Chamberlin filter. It provides three filtering modes (low-pass, band-pass, and high-pass) and a bypass mode. To get the current mode, use [GetShapeFiltVolMode](./getshapefiltvolmode.md). 

The filtering behavior is designed to be identical to that in XAudio2. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



