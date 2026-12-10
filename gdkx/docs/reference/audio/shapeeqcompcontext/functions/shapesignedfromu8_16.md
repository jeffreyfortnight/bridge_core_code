---
author: M-Stahl
title: "ShapeSignedFromU8_16"
description: "Combines an 8-bit integer and a 16-bit integer into a 32-bit integer."
kindex: ShapeSignedFromU8_16
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeSignedFromU8_16  

Combines an 8-bit integer and a 16-bit integer into a 32-bit integer. 

## Syntax  
  
```cpp
INT32 ShapeSignedFromU8_16(  
         UINT32 highU8,  
         UINT32 lowU16  
)  
```  
  
### Parameters  
  
*highU8* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 8-bit integer.  

*lowU16* &nbsp;&nbsp;  
Type: UINT32  
  
An unsigned 16-bit integer.  
  
### Return value 

Type: INT32
  
A signed 32-bit integer, with the 8-bit integer in the upper bits and the 16-bit integer in the lower bits. 

## Remarks

This function places the specified 8-bit integer in the upper bits and the specified 16-bit integer in the lower bits. 

To place the 16-bit integer in the upper bits and the 8-bit integer in the lower bits, use [ShapeSignedFromU16_8](./shapesignedfromu16_8.md). 

To change an unsigned 24-bit integer into a signed 32-bit integer, use [ShapeSignedFromU24](./shapesignedfromu24.md). 
  
## Requirements  
  
**Header:** shapeeqcompcontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeEqCompContext](../reference\audio\shapeeqcompcontext/shapeeqcompcontext_members.md)  
  



