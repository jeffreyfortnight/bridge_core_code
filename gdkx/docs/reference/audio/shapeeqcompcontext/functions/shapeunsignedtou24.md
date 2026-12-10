---
author: M-Stahl
title: "ShapeUnsignedToU24"
description: "Takes an unsigned 32-bit integer and returns the value in the upper 24 bits of an unsigned 32-bit integer."
kindex: ShapeUnsignedToU24
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeUnsignedToU24  

Takes an unsigned 32-bit integer and returns the value in the upper 24 bits of an unsigned 32-bit integer. 

## Syntax  
  
```cpp
UINT32 ShapeUnsignedToU24(  
         UINT32 value  
)  
```  
  
### Parameters  
  
*value* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 32-bit integer.  
  
### Return value 

Type: UINT32
  
An unsigned 32-bit integer, with the input value in the upper 24 bits. 

## Remarks

This function returns the value of an unsigned 32-bit integer in the upper 24 bits of an unsigned 32-bit integer. 

To return the value in the upper 16 bits of an unsigned 32-bit integer, use [ShapeUnsignedToU16](./shapeunsignedtou16.md). 

To return the value of a *signed* 32-bit integer in the upper 24 bits of an unsigned 32-bit integer, use [ShapeSignedToU24](./shapesignedtou24.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



