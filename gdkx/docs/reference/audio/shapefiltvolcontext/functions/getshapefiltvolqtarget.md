---
author: M-Stahl
title: "GetShapeFiltVolQTarget"
description: "Gets the Q (quality) factor target."
kindex: GetShapeFiltVolQTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeFiltVolQTarget  

Gets the Q (quality) factor target. 

## Syntax  
  
```cpp
float GetShapeFiltVolQTarget(  
         const SHAPE_FILTVOL_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 
  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 
  
### Return value 

Type: float
  
The Q factor target. 
  
## Remarks 

The Filter/Volume (FLTVOL) block is implemented as a Chamberlin filter. The greater the value of Q, the narrower the bandwidth of the filter. To change the value of the Q target, use [SetShapeFiltVolQTarget](./setshapefiltvolqtarget.md). 

The filtering behavior is designed to be identical to that in XAudio2. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
      
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[GetShapeFiltVolQ](./getshapefiltvolq.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



