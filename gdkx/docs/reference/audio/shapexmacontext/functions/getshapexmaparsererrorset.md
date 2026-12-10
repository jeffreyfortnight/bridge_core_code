---
author: M-Stahl
title: "GetShapeXmaParserErrorSet"
description: "Gets a flag that indicates whether an XMA parser error has occurred."
kindex: GetShapeXmaParserErrorSet
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaParserErrorSet  

Gets a flag that indicates whether an XMA parser error has occurred.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
bool GetShapeXmaParserErrorSet(  
         const SHAPE_XMA_CONTEXT* context  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

<a id="retvalSection"></a>

### Return value  

Type: bool
  
True if a parser error has occurred.  

<a id="remarksSection"></a>

## Remarks  

The Scalable Hardware Audio Processing Engine (SHAPE) uses the Status and Reporting Queue (SRQ) to report various events that don't require real-time responses.  

If the return value is true, call [GetShapeXmaParserErrorStatus](./getshapexmaparsererrorstatus.md) to obtain the error value.  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



