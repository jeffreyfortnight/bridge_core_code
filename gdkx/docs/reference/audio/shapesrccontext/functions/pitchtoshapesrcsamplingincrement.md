---
author: M-Stahl
title: "PitchToShapeSrcSamplingIncrement"
description: "Converts a pitch value to an SRC sampling increment."
kindex: PitchToShapeSrcSamplingIncrement
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# PitchToShapeSrcSamplingIncrement  

Converts a pitch value to a Sample Rate Convertor (SRC) sampling increment. 

## Syntax  
  
```cpp
UINT32 PitchToShapeSrcSamplingIncrement(  
         float val  
)  
```  
  
### Parameters  
  
*val* &nbsp;&nbsp;  
Type: float  
  
The pitch. 
  
### Return value 

Type: UINT32
  
The sampling increment. 
  
## Remarks 

Pitch values are in the range 0.0625-3.99. (However, values outside this range do not return an error.) 

To convert a sampling increment to a pitch value, use [ShapeSrcSamplingIncrementToPitch](./shapesrcsamplingincrementtopitch.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



