---
author: aablackm
title: "PIX_COLOR_INDEX"
description: "Specifies a set of unique event categories and lets PIX choose the colors to represent each category."
kindex:
- PIX_COLOR_INDEX
- PIX, PIX_COLOR_INDEX
ms.author: mattployhar
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: public
---

# PIX_COLOR_INDEX  
  
Specifies a set of unique event categories and lets PIX choose the colors to represent each category.  
  
## Syntax  
  
```cpp
UINT PIX_COLOR_INDEX(  
         BYTE i  
)  
```  
  
### Parameters  
  
*i* &nbsp;&nbsp;  
Type: BYTE  
  
The index of the color.  
  
### Return value
Type: UINT
  
Returns a UINT containing the color representing the category.  

## Remarks  
  
Use the PIX_COLOR\* functions to specify colors to pass as metadata to a PIX event/marker API. Use [PIX_COLOR](../tools\tools-console\pix/pix.md) to specify a particular color for an event. Or, use `PIX_COLOR_INDEX` to specify a set of unique event categories, and let PIX choose the colors to represent each category. `PIX_COLOR_INDEX` allows for eight distinct color indexes to be used. The function will wrap the index values using *i* % 8 to choose the index that will determine the appropriate color.  
The PIX_COLOR\* functions can be used to determine the color parameter for a number of functions to represent how they will be displayed in a PIX chart. Those functions include the overloaded methods [PIXBeginEvent](../tools\tools-console\pix/pix.md) and [PIXSetMarker](../tools\tools-console\pix/pix.md).  
  
## Requirements  
  
**Header:** pix3.h
  
**Library:** pixevt.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[PIX_COLOR](../tools\tools-console\pix/pix.md)  
[PIXBeginEvent](../tools\tools-console\pix/pix.md)  
[PIXSetMarker](../tools\tools-console\pix/pix.md)  
[PIX3](../tools\tools-console\pix/pix.md)  
[PIX (NDA topic)](../tools\tools-console\pix/pix.md)  


