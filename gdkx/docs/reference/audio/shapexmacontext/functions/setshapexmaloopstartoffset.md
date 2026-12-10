---
author: M-Stahl
title: "SetShapeXmaLoopStartOffset"
description: "Sets the start offset of the XMA context loop."
kindex: SetShapeXmaLoopStartOffset
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaLoopStartOffset  

Sets the start offset of the XMA context loop.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaLoopStartOffset(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 offset  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*offset* &nbsp;&nbsp;  
Type: UINT32  
  
The offset, in bits, from the read-buffer pointer, where decoding is to start.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT  
  
HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

For guidance on XMA context loops, see [Guidelines for using SRC for PCM and XMA data](acp-overview.md#ID4EUPAC) in [ACP overview](../features\console\audio\overviews/acp-overview.md).  

To get the current start offset, use [GetShapeXmaLoopStartOffset](./getshapexmaloopstartoffset.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



