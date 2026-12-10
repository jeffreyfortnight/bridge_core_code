---
author: M-Stahl
title: "ShapeSignedToLowU8"
description: "Takes a signed 32-bit integer and returns the value in the lower 8 bits of an unsigned 32-bit integer."
kindex: ShapeSignedToLowU8
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedToLowU8  

Takes a signed 32-bit integer and returns the value in the lower 8 bits of an unsigned 32-bit integer. 

## Syntax  
  
```cpp
UINT32 ShapeSignedToLowU8(  
         INT32 value  
)  
```  
  
### Parameters  
  
*value* &nbsp;&nbsp;  
Type: INT32  
  
A signed 32-bit integer.  
  
### Return value 

Type: UINT32
  
An unsigned 32-bit integer, with the input value in the lower 8 bits. 

## Remarks

This function changes a signed 32-bit integer into a unsigned 32-bit integer, with the original value in the lower 8 bits. 

To place the original value in the lower 16 bits, use [ShapeSignedToLowU16](./shapesignedtolowu16.md). 

To place the original value in the *upper* 8 bits, use [ShapeSignedToHighU8](./shapesignedtohighu8.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



