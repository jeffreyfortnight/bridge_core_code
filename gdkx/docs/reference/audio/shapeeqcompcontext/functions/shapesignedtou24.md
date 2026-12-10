---
author: M-Stahl
title: "ShapeSignedToU24"
description: "Takes a signed 32-bit integer and returns the value in the upper 24 bits of an unsigned 32-bit integer."
kindex: ShapeSignedToU24
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedToU24  

Takes a signed 32-bit integer and returns the value in the upper 24 bits of an unsigned 32-bit integer.  

## Syntax  
  
```cpp
UINT32 ShapeSignedToU24(  
         INT32 value  
)  
```  
  
### Parameters  
  
*value* &nbsp;&nbsp;  
Type: INT32  
  
A signed 32-bit integer.  
  
### Return value 

Type: UINT32
  
An unsigned 32-bit integer, with the input value in the upper 24 bits.  
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

## Remarks

This function changes a signed 32-bit integer into an unsigned 32-bit integer, with the original value in the upper 24 bits. 

To change an unsigned 24-bit integer into a signed 32-bit integer, use [ShapeSignedFromU24](./shapesignedfromu24.md). 

To change an unsigned 32-bit integer into an unsigned 24-bit integer, use [ShapeUnsignedToU24](./shapeunsignedtou24.md). 
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



