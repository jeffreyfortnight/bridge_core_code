---
author: M-Stahl
title: "SetShapeXmaInputBufferValid"
description: "Sets the validity flags of the input buffers."
kindex: SetShapeXmaInputBufferValid
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaInputBufferValid  

Sets the validity flags of the input buffers.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaInputBufferValid(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 valid  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*valid* &nbsp;&nbsp;  
Type: UINT32  
  
Validity flags for the input buffers.  

| Value | Description | 
| --- | --- | 
| 00 | Neither buffer is valid. | 
| 01 | Only buffer 0 (left) is valid. | 
| 10 | Only buffer 1 (right) is valid. | 
| 11 | Both buffers are valid. | 
  
<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.  
  
<a id="remarksSection"></a>

## Remarks  
  
To get the validity flags of the input buffers, use [GetShapeXmaInputBufferValid](./getshapexmainputbuffervalid.md). 

To set the validity flag of the output buffer, use [SetShapeXmaOutputBufferValid](./setshapexmaoutputbuffervalid.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also   

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



