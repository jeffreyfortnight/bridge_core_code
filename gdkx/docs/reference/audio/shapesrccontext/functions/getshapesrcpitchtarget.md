---
author: M-Stahl
title: "GetShapeSrcPitchTarget"
description: "Gets the pitch target."
kindex: GetShapeSrcPitchTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcPitchTarget  

Gets the pitch target.  

## Syntax  
  
```cpp
float GetShapeSrcPitchTarget(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object.  
  
### Return value 

Type: float
  
The pitch target.  
  
## Remarks 

The Sample Rate Convertor (SRC) block reads PCM samples and performs sample-rate conversion and pitch shifting. Pitch target and pitch values are in the range 0.0625-3.99. To change the pitch target, use [SetShapeSrcPitchTarget](./setshapesrcpitchtarget.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeSrcPitch](./getshapesrcpitch.md)  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



