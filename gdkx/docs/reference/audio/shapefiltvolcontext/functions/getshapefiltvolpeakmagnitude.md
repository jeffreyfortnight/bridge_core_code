---
author: M-Stahl
title: "GetShapeFiltVolPeakMagnitude"
description: "Gets the peak magnitude."
kindex: GetShapeFiltVolPeakMagnitude
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolPeakMagnitude  

Gets the peak magnitude. 

## Syntax  
  
```cpp
float GetShapeFiltVolPeakMagnitude(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: float
  
The peak magnitude.   

## Remarks 

Each hardware block maintains two four-bit numbers that represent the magnitude of the output of the hardware block. The magnitude is calculated by determining the peak output during the audio frame and by counting the leading zeros of the absolute value of the peak. One four-bit number is maintained with the persistent peak magnitude, and the other is reset by the hardware for every audio frame. 

For more information, see [Overflow, magnitude, and saturation](shape-overview.md#ID4ELAAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
      
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



