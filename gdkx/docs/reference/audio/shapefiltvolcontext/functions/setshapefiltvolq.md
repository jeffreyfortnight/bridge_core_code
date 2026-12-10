---
author: M-Stahl
title: "SetShapeFiltVolQ"
description: "Sets the Q (quality) factor."
kindex: SetShapeFiltVolQ
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeFiltVolQ  

Sets the Q (quality) factor. 

## Syntax  
  
```cpp
HRESULT SetShapeFiltVolQ(  
         SHAPE_FILTVOL_CONTEXT* context,  
         float q  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

*q* &nbsp;&nbsp;  
Type: float 
  
The Q factor. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  
  
## Remarks 

The Filter/Volume (FLTVOL) block is implemented as a Chamberlin filter. The greater the value of Q, the narrower the bandwidth of the filter. To get the current value of Q, use [GetShapeFiltVolQ](./getshapefiltvolq.md). 

The filtering behavior is designed to be identical to that in XAudio2. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
      
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeFiltVolQTarget](./setshapefiltvolqtarget.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



