---
author: M-Stahl
title: "SHAPE_EQCOMP_EXPAND_MODE"
description: "Compressor-Expander modes."
kindex: SHAPE_EQCOMP_EXPAND_MODE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_EQCOMP_EXPAND_MODE  

Compressor-Expander modes. 

## Syntax  
  
```cpp
enum SHAPE_EQCOMP_EXPAND_MODE    
{  
    SHAPE_EQCOMP_EXPAND_MODE_COMPRESSOR,  
    SHAPE_EQCOMP_EXPAND_MODE_EXPANDER  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_EQCOMP_EXPAND_MODE_COMPRESSOR | Compression mode. |  
| SHAPE_EQCOMP_EXPAND_MODE_EXPANDER | Expansion mode. |  
  
## Remarks 

This enumeration is used by the [GetShapeEqCompEnableCompressor](../functions/getshapeeqcompenablecompressor.md) and [SetShapeEqCompEnableCompressor](../functions/setshapeeqcompenablecompressor.md) functions. When `SHAPE_EQCOMP_EXPAND_MODE_COMPRESSOR` is specified, the EQ/Compressor-Expander block is in compression mode; when `SHAPE_EQCOMP_EXPAND_MODE_EXPANDER` is specified, the EQ/Compressor-Expander block is in expansion mode. 

For more information, see [Equalization and compression](shape-overview.md#ID4ECF) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



