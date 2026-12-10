---
author: M-Stahl
title: "GetShapeSrcPitch"
description: "Gets the pitch."
kindex: GetShapeSrcPitch
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcPitch  

Gets the pitch. 

## Syntax  
  
```cpp
float GetShapeSrcPitch(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: float
  
The pitch.  
  
## Remarks 

The Sample Rate Convertor (SRC) block reads PCM samples and performs sample-rate conversion and pitch shifting. Pitch and pitch target values are in the range 0.0625-3.99. To change the pitch, use [SetShapeSrcPitch](./setshapesrcpitchtarget.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeSrcPitchTarget](./getshapesrcpitch.md)  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



