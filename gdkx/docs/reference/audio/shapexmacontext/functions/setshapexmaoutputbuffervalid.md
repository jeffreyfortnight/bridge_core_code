---
author: M-Stahl
title: "SetShapeXmaOutputBufferValid"
description: "Sets the validity flag of the output buffer."
kindex: SetShapeXmaOutputBufferValid
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaOutputBufferValid  

Sets the validity flag of the output buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaOutputBufferValid(  
         SHAPE_XMA_CONTEXT* context,  
         bool valid  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*valid* &nbsp;&nbsp;  
Type: bool  
  
True specifies that the output buffer is valid.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

To get the validity flag of the output buffer, use [GetShapeXmaOutputBufferValid](./getshapexmaoutputbuffervalid.md). 

To set the validity flags of the input buffers, use [SetShapeXmaInputBufferValid](./setshapexmainputbuffervalid.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



