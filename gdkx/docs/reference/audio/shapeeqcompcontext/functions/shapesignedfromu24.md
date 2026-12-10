---
author: M-Stahl
title: "ShapeSignedFromU24"
description: "Takes an unsigned 24-bit integer and returns a signed 32-bit integer."
kindex: ShapeSignedFromU24
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedFromU24  

Takes an unsigned 24-bit integer and returns a signed 32-bit integer.  

## Syntax  
  
```cpp
INT32 ShapeSignedFromU24(  
         UINT32 u24  
)  
```  
  
### Parameters  
  
*u24* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 24-bit integer. 
  
### Return value
Type: INT32
  
A signed 32-bit integer.  

## Remarks

This function changes an unsigned 24-bit integer into a signed 32-bit integer. 

To change a signed 32-bit integer into an unsigned 24-bit integer, use [ShapeSignedToU24](./shapesignedtou24.md). 

To change an unsigned 32-bit integer into an unsigned 24-bit integer, use [ShapeUnsignedToU24](./shapeunsignedtou24.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



