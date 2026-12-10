---
author: M-Stahl
title: "SetShapeFiltVolFrequencyTarget"
description: "Sets the frequency target of a FLTVOL context."
kindex: SetShapeFiltVolFrequencyTarget
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeFiltVolFrequencyTarget  

Sets the frequency target of a FLTVOL context. 

## Syntax  
  
```cpp
HRESULT SetShapeFiltVolFrequencyTarget(  
         SHAPE_FILTVOL_CONTEXT* context,  
         float frequencyTarget  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md)* 

  
Pointer to a [SHAPE_FILTVOL_CONTEXT](../structs/shape_filtvol_context.md) object. 

*frequencyTarget* &nbsp;&nbsp;  
Type: float 
  
The frequency target. Must be in the range 0-7999 Hz. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.  

## Remarks 

The Filter/Volume (FLTVOL) block is implemented as a Chamberlin filter. To get the current frequency target, use [GetShapeFiltVolFrequencyTarget](./getshapefiltvolfrequency.md). 

The filtering behavior is designed to be identical to that in XAudio2. 

For more information, see the [Filter/volume block (FLTVOL)](shape-overview.md#ID4EBH) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapefiltvolcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SetShapeFiltVolFrequency](./setshapefiltvolfrequency.md)  
[ShapeFiltVolContext](../reference\audio\shapefiltvolcontext/shapefiltvolcontext_members.md)  
  



