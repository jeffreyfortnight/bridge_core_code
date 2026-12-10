---
author: M-Stahl
title: "ShapeSrcSamplingIncrementToPitch"
description: "Converts an SRC sampling increment to a pitch value."
kindex: ShapeSrcSamplingIncrementToPitch
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSrcSamplingIncrementToPitch  

Converts a Sample Rate Convertor (SRC) sampling increment to a pitch value. 

## Syntax  
  
```cpp
float ShapeSrcSamplingIncrementToPitch(  
         UINT32 val  
)  
```  
  
### Parameters  
  
*val* &nbsp;&nbsp;  
Type: UINT32  
  
The sampling increment. 
  
### Return value 

Type: float
  
The pitch. 
  
## Remarks 

Pitch values are in the range 0.0625-3.99. (However, the *val* parameter is not checked to ensure that the return value is in the range.) 

To convert a pitch value to a sampling increment, use [PitchToShapeSrcSamplingIncrement](./pitchtoshapesrcsamplingincrement.md). 

For more information about the SRC, see [Sample Rate Convertor (SRC) block](shape-overview.md#ID4EOE) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



