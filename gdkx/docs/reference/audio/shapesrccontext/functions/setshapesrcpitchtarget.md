---
author: M-Stahl
title: "SetShapeSrcPitchTarget"
description: "Sets the pitch target."
kindex: SetShapeSrcPitchTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeSrcPitchTarget  

Sets the pitch target.  

## Syntax  
  
```cpp
HRESULT SetShapeSrcPitchTarget(  
         SHAPE_SRC_CONTEXT* context,  
         float pitchTarget  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object.  

*pitchTarget* &nbsp;&nbsp;  
Type: float  
  
The pitch target.  
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.   
  
## Remarks 

The Sample Rate Convertor (SRC) block reads PCM samples and performs sample-rate conversion and pitch shifting. Pitch target and pitch values are in the range 0.0625-3.99. To get the current pitch target, use [GetShapeSrcPitchTarget](./getshapesrcpitch.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeSrcPitch](./setshapesrcpitchtarget.md)  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



