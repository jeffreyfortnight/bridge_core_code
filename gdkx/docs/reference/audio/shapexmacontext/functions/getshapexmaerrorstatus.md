---
author: M-Stahl
title: "GetShapeXmaErrorStatus"
description: "Gets the current error values."
kindex: GetShapeXmaErrorStatus
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaErrorStatus  

Gets the current error values.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaErrorStatus(  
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
  
One or more error values.  

| Error | Value |  
| --- | --- |  
| SHAPE_XMA_ERROR_STATUS_NO_ERROR_OCCURRED_ERRORSET_IS_0 | 0 |  
| SHAPE_XMA_ERROR_STATUS_WRITE_BUFFER_INVALID_VALIDWR_IS_0 | 1 |  
| SHAPE_XMA_ERROR_STATUS_INSUFFICIENT_WRITE_BUFFER_SPACE_VALIDWR_IS_1 | 2 |  
| SHAPE_XMA_ERROR_STATUS_READ_BUFFER_INVALID_VALIDBUFFER_CURRBUF_IS_0 | 4 |  
| SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOUNDARY_INTO_INVALID_READ_BUFFER_VALIDBUFFER_CURRBUF_IS_0 | 8 |  
| SHAPE_XMA_ERROR_STATUS_FRAME_CROSSES_BOTH_READ_BUFFER_BOUNDARIES | 16 |  
  
<a id="remarksSection"></a>

## Remarks  

The Scalable Hardware Audio Processing Engine (SHAPE) uses the Status and Reporting Queue (SRQ) to report various events that don't require real-time responses.  

To determine whether an error has occurred, use [GetShapeXmaErrorSet](./getshapexmaerrorset.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



