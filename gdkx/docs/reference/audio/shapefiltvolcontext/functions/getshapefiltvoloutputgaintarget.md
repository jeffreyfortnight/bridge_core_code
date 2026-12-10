---
author: M-Stahl
title: "GetShapeFiltVolOutputGainTarget"
description: "Gets the output gain target."
kindex: GetShapeFiltVolOutputGainTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolOutputGainTarget  

Gets the output gain target. 

## Syntax  
  
```cpp
float GetShapeFiltVolOutputGainTarget(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: float
  
The gain target. 
  
## Remarks 

Gain target and gain are amplitude values in the range of -2.0 to 2.0, with negative values inverting the signal. 

| Values | Description |  
| :--- | :--- |  
| 1.0 to 2.0 | Amplification |  
| 1.0 | Unity gain |  
| 0.0 to 1.0 | Gain reduction |  
| 0.0 | Silence |  
| -1.0 to 0.0 |  Gain reduction; inverted signal |  
| -1.0 | Unity gain; inverted signal |  
| -2.0 to -1.0 | Amplification; inverted signal |  

To change the output gain target, use [SetShapeFiltVolOutputGainTarget](./setshapefiltvoloutputgain.md). 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeFiltVolOutputGain](./getshapefiltvoloutputgaintarget.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



