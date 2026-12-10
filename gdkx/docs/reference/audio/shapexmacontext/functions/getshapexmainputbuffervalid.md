---
author: M-Stahl
title: "GetShapeXmaInputBufferValid"
description: "Gets the validity flags of the input buffers."
kindex: GetShapeXmaInputBufferValid
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaInputBufferValid  

Gets the validity flags of the input buffers.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
UINT32 GetShapeXmaInputBufferValid(  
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

Validity flags for the input buffers.  

| Value | Description | 
| --- | --- | 
| 00 | Neither buffer is valid. | 
| 01 | Only buffer 0 (left) is valid. | 
| 10 | Only buffer 1 (right) is valid. | 
| 11 | Both buffers are valid. | 
  
<a id="remarksSection"></a>

## Remarks  

To set the validity flags of the input buffers, use [SetShapeXmaInputBufferValid](./setshapexmainputbuffervalid.md). 

To get the validity flag of the output buffer, use [GetShapeXmaOutputBufferValid](./getshapexmaoutputbuffervalid.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



