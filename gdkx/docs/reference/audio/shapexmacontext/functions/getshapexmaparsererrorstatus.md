---
author: M-Stahl
title: "GetShapeXmaParserErrorStatus"
description: "Gets the current XMA parser error value."
kindex: GetShapeXmaParserErrorStatus
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaParserErrorStatus  

Gets the current XMA parser error value.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaParserErrorStatus(  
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

Type: UINT32
  
A parser error value.  

| Error | Value |  
| --- | --- |  
| SHAPE_XMA_PARSER_ERROR_STATUS_UNKNOWN_STATE | 1 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_OUT_OF_RANGE | 2 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_FRAME_SIZE_EXCEEDED  | 3 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_BITSTREAM_CORRUPTION | 4 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_BARKVLC_ERROR | 5 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_BARKRLC_ERROR | 6 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_VLC4D_ERROR | 7 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_VLC2D_ERROR | 8 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_VLC1D_ERROR | 9 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_RLC0_ERROR | 10 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_RLC1_ERROR | 11 |  
| SHAPE_XMA_PARSER_ERROR_STATUS_LARGEVAL24_ERROR | 15 |  

<a id="remarksSection"></a>

## Remarks  

The Scalable Hardware Audio Processing Engine (SHAPE) uses the Status and Reporting Queue (SRQ) to report various events that don't require real-time responses.  

To determine whether a parser error has occurred, use [GetShapeXmaParserErrorSet](./getshapexmaparsererrorset.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



