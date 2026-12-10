---
author: M-Stahl
title: "SetShapeXmaNumChannels"
description: "Sets the number of channels."
kindex: SetShapeXmaNumChannels
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeXmaNumChannels  

Sets the number of channels.   

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
HRESULT SetShapeXmaNumChannels(  
         SHAPE_XMA_CONTEXT* context,  
         UINT32 numChannels  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md)\*  
  
Pointer to a [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object.  

*numChannels* &nbsp;&nbsp;  
Type: UINT32  
  
Number of channels; either 1 (mono) or 2 (stereo).  

<a id="retvalSection"></a>

### Return value  

Type: HRESULT
  
HRESULT success or error code.  
 
<a id="remarksSection"></a>

## Remarks  

This function sets the actual number of channels in the context. (In the [SHAPE_XMA_CONTEXT](../structs/shape_xma_context.md) object, the `numChannels` member contains the values 0 \[mono\] or 1 \[stereo\].)  

To get the current number of channels, use [GetShapeXmaNumChannels](./getshapexmanumchannels.md).  

For more information, see the [XMA](shape-overview.md#ID4EYD) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  

<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** shapexmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  

[ShapeXmaContext](../reference\audio\shapexmacontext/shapexmacontext_members.md)  
  



