---
author: M-Stahl
title: "SetShapeXmaInputBuffer0Size"
description: "Sets the size of the left input buffer."
kindex: SetShapeXmaInputBuffer0Size
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaInputBuffer0Size  

Sets the size of the left input buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaInputBuffer0Size(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 size  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*size* &nbsp;&nbsp;  
Type: UINT32  
  
The size of the left input buffer. Must be a multiple of 2048 bytes and no larger than `SHAPE_XMA_MAX_INPUT_BUFFER_SIZE`.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.   

<a id="remarksSection"></a>

## Remarks  

To set the size of the right input buffer, use [SetShapeXmaInputBuffer1Size](./setshapexmainputbuffer1.md). 

To get the size of the left input buffer, use [GetShapeXmaInputBuffer0Size](./getshapexmainputbuffer0.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
 
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



