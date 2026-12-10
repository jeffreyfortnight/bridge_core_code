---
author: M-Stahl
title: "SetShapeSrcPitch"
description: "Sets the pitch."
kindex: SetShapeSrcPitch
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeSrcPitch  

Sets the pitch.  

## Syntax  
  
```cpp
HRESULT SetShapeSrcPitch(  
         SHAPE_SRC_CONTEXT* context,  
         float pitch  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 

*pitch* &nbsp;&nbsp;  
Type: float  
  
The pitch.  
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  

## Remarks 

The Sample Rate Convertor (SRC) block reads PCM samples and performs sample-rate conversion and pitch shifting. Pitch and pitch target values are in the range 0.0625-3.99. To get the current pitch, use [GetShapeSrcPitch](./getshapesrcpitch.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeSrcPitchTarget](./setshapesrcpitchtarget.md)  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)  
  



