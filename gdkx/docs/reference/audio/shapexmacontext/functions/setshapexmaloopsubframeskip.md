---
author: M-Stahl
title: "SetShapeXmaLoopSubframeSkip"
description: "Sets the number of subframes to skip at the start of the loop."
kindex: SetShapeXmaLoopSubframeSkip
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaLoopSubframeSkip  

Sets the number of subframes to skip at the start of the loop.  

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaLoopSubframeSkip(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 numSubframes  
)  
```  
  
<a id="parametersSection"></a>

### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*numSubframes* &nbsp;&nbsp;  
Type: UINT32  
  
Number of subframes (from 0 through 4) to skip before decoding begins.  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.  

<a id="remarksSection"></a>

## Remarks  

For guidance on XMA context loops, see [Guidelines for using SRC for PCM and XMA data](acp-overview.md#ID4EUPAC) in [ACP overview](../features\console\audio\overviews/acp-overview.md).  

To get the current number of subframes to skip, use [GetShapeXmaLoopSubframeSkip](./getshapexmaloopsubframeskip.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** shapexmacontext.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>

## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



