---
author: M-Stahl
title: "ShapeSignedToHighU16"
description: "Takes a signed 32-bit integer and returns the value in the upper 16 bits of an unsigned 32-bit integer."
kindex: ShapeSignedToHighU16
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedToHighU16  

Takes a signed 32-bit integer and returns the value in the upper 16 bits of an unsigned 32-bit integer.  

## Syntax  
  
```cpp
UINT32 ShapeSignedToHighU16(  
         INT32 value  
)  
```  
  
### Parameters  
  
*value* &nbsp;&nbsp;  
Type: INT32  
  
A signed 32-bit integer.  
  
### Return value 

Type: UINT32
  
An unsigned 32-bit integer, with the input value in the upper 16 bits. 

## Remarks

This function changes a signed 32-bit integer into a unsigned 32-bit integer, with the original value in the upper 16 bits. 

To place the original value in the *lower* 16 bits, use [ShapeSignedToLowU16](./shapesignedtolowu16.md). 

`ShapeSignedToHighU16` is functionally equivalent to [ShapeSignedToU16](./shapesignedtou16.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



