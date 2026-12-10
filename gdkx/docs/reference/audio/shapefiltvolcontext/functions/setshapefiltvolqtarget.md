---
author: M-Stahl
title: "SetShapeFiltVolQTarget"
description: "Sets the Q (quality) factor target."
kindex: SetShapeFiltVolQTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeFiltVolQTarget  

Sets the Q (quality) factor target. 

## Syntax  
  
```cpp
HRESULT SetShapeFiltVolQTarget(  
         SHAPE_FILTVOL_CONTEXT* context,  
         float qTarget  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

*qTarget* &nbsp;&nbsp;  
Type: float 
  
The Q factor target. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.   
  
## Remarks 

The Filter/Volume (FLTVOL) block is implemented as a Chamberlin filter. The greater the value of Q, the narrower the bandwidth of the filter. To get the current value of the Q target, use [GetShapeFiltVolQTarget](./getshapefiltvolq.md). 

The filtering behavior is designed to be identical to that in XAudio2. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
      
## Requirements 
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeFiltVolQ](./setshapefiltvolqtarget.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



