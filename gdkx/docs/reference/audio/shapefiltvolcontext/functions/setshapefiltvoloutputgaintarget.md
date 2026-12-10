---
author: M-Stahl
title: "SetShapeFiltVolOutputGainTarget"
description: "Sets the output gain target."
kindex: SetShapeFiltVolOutputGainTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeFiltVolOutputGainTarget  

Sets the output gain target. 

## Syntax  
  
```cpp
HRESULT SetShapeFiltVolOutputGainTarget(  
         SHAPE_FILTVOL_CONTEXT* context,  
         float outputGainTarget  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

*outputGainTarget* &nbsp;&nbsp;  
Type: float 
  
The output gain target.  
  
### Return value 

Type: HRESULT
  
HRESULT success or error code. 
  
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

To get the current output gain target, use [GetShapeFiltVolOutputGainTarget](./getshapefiltvoloutputgaintarget.md). 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeFiltVolOutputGain](./setshapefiltvoloutputgain.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



