---
author: M-Stahl
title: "SHAPE_EQCOMP_SIDECHAIN_MODE"
description: "Sidechain modes."
kindex: SHAPE_EQCOMP_SIDECHAIN_MODE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_EQCOMP_SIDECHAIN_MODE  

Sidechain modes.  

## Syntax  
  
```cpp
enum SHAPE_EQCOMP_SIDECHAIN_MODE    
{  
    SHAPE_EQCOMP_SIDECHAIN_MODE_NORMAL,  
    SHAPE_EQCOMP_SIDECHAIN_MODE_INTERNAL,  
    SHAPE_EQCOMP_SIDECHAIN_MODE_EXTERNAL  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_EQCOMP_SIDECHAIN_MODE_NORMAL | Normal mode. |  
| SHAPE_EQCOMP_SIDECHAIN_MODE_INTERNAL | Internal mode. |  
| SHAPE_EQCOMP_SIDECHAIN_MODE_EXTERNAL | External mode. |  
  
## Remarks  

This enumeration is used in the [GetShapeEqCompSidechainMode](../functions/getshapeeqcompsidechainmode.md) and [SetShapeEqCompSidechainMode](../functions/setshapeeqcompsidechainmode.md) functions. 

The EQ/Compressor-Expander block takes input from one or two mix buffers: 

- One input is the audio signal to be processed. 
- The second input, called *sidechain*, is the optional control signal used to determine the audio compression. 
  
The processing of each of the modes is shown in the following diagram. 

**Normal, Internal, and External modes.**  
![Diagram that shows the processing sequences for Normal, Internal, and External modes.](eqcompressor.png) 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



