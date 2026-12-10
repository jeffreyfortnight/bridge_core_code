---
author: M-Stahl
title: "SetShapeXmaNumLoops"
description: "Sets the number of XMA context loops."
kindex: SetShapeXmaNumLoops
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaNumLoops  

Sets the number of XMA context loops.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaNumLoops(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 numLoops  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*numLoops* &nbsp;&nbsp;  
Type: UINT32  
  
Number of loops, from zero to `SHAPE_XMA_MAX_LOOP_COUNT` (254). `SHAPE_XMA_INFINITE_LOOP_COUNT` (255) specifies continuous looping.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  
  
HRESULT success or error code.  
  
<a id="remarksSection"></a>

## Remarks  
  
For guidance on XMA context loops, see [Guidelines for using SRC for PCM and XMA data](acp-overview.md#ID4EUPAC) in [ACP overview](../features\console\audio\overviews/acp-overview.md).  

To get the current number of loops, use [GetShapeXmaNumLoops](./getshapexmanumloops.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



