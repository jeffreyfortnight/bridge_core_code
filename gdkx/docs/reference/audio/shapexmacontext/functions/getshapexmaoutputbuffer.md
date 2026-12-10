---
author: M-Stahl
title: "GetShapeXmaOutputBuffer"
description: "Gets the address of the output buffer."
kindex: GetShapeXmaOutputBuffer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeXmaOutputBuffer  

Gets the address of the output buffer.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
void* GetShapeXmaOutputBuffer(  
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

Type: void*
  
Pointer to the output buffer.  

<a id="remarksSection"></a>

## Remarks  

To set the address of the output buffer by using a pointer, use [SetShapeXmaOutputBuffer(SHAPE_XMA_CONTEXT\*, void\*)](./setshapexmaoutputbuffer_2.md). 

To set the address of the output buffer by using a physical address, use [SetShapeXmaOutputBuffer(SHAPE_XMA_CONTEXT\*, APU_ADDRESS)](./setshapexmaoutputbuffer_2.md). 

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



