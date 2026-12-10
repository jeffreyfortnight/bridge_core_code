---
author: sdgmiller
title: "D3D12XBOX_VIEW_RECT (Xbox One family)"
description: "Defines a view rectangle in normalized floating-point coordinates."
kindex: D3D12XBOX_VIEW_RECT
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_VIEW_RECT (Xbox One family)  

Defines a view rectangle in normalized floating-point coordinates.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_VIEW_RECT
{
    FLOAT left;
    FLOAT top;
    FLOAT right;
    FLOAT bottom;
} D3D12XBOX_VIEW_RECT;
```
  
### Members  
  
*left*  
Type: FLOAT  
  
The normalized x-coordinate of the left side of a rectangle, inclusive. 
  
*top*  
Type: FLOAT  
  
The normalized y-coordinate of the top side of a rectangle, inclusive. 
  
*right*  
Type: FLOAT  
  
The normalized x-coordinate of the right side of a rectangle, exclusive. 
  
*bottom*  
Type: FLOAT  
  
The normalized y-coordinate of the bottom side of a rectangle, exclusive.   
    

## Remarks

Coordinates are normalized in the sense that they will be scaled according to the native dimensions of the view to which they are applied.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[D3D12XBOX_PRESENT_PLANE_PARAMETERS](./d3d12xbox_present_plane_parameters.md)
  
  

