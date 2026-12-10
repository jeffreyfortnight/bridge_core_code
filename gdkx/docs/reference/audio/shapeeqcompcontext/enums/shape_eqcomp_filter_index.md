---
author: M-Stahl
title: "SHAPE_EQCOMP_FILTER_INDEX"
description: "Equalizer filters."
kindex: SHAPE_EQCOMP_FILTER_INDEX
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_EQCOMP_FILTER_INDEX  

Equalizer filters.  

## Syntax  
  
```cpp
enum SHAPE_EQCOMP_FILTER_INDEX    
{  
    SHAPE_EQCOMP_FILTER_INDEX_A,  
    SHAPE_EQCOMP_FILTER_INDEX_B,  
    SHAPE_EQCOMP_FILTER_INDEX_C  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_EQCOMP_FILTER_INDEX_A | First (A) biquad filter |  
| SHAPE_EQCOMP_FILTER_INDEX_B | Second (B) biquad filter | 
| SHAPE_EQCOMP_FILTER_INDEX_C | Third (C) biquad filter |  
  
## Remarks

The equalizer is implemented as three serial biquad filters, designated as A, B, and C. The coefficients are stored in a [SHAPE_EQCOMP_CONTEXT](../structs/shape_eqcomp_context.md) structure.

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



