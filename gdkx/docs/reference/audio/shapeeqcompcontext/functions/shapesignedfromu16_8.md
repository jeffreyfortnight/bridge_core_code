---
author: M-Stahl
title: "ShapeSignedFromU16_8"
description: "Combines a 16-bit integer and an 8-bit integer into a 32-bit integer."
kindex: ShapeSignedFromU16_8
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedFromU16_8 

Combines a 16-bit integer and an 8-bit integer into a 32-bit integer. 

## Syntax 
  
```cpp
INT32 ShapeSignedFromU16_8(  
         UINT32 highU16,  
         UINT32 lowU8  
)  
```  
  
### Parameters  
  
*highU16* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 16-bit integer.  

*lowU8* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 8-bit integer.  
  
### Return value 

Type: INT32
  
A signed 32-bit integer, with the 16-bit integer in the upper bits and the 8-bit integer in the lower bits.  
  
## Remarks

This function places the specified 16-bit integer in the upper bits and the specified 8-bit integer in the lower bits. 

To place the 8-bit integer in the upper bits and the 16-bit integer in the lower bits, use [ShapeSignedFromU8_16](./shapesignedfromu8_16.md). 

To change an unsigned 24-bit integer into a signed 32-bit integer, use [ShapeSignedFromU24](./shapesignedfromu24.md). 

## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



