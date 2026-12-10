---
author: aablackm
title: "PIXEndEvent(void*)"
description: "Defines the end of a user-defined event."
kindex:
- PIXEndEvent
- PIX, PIXEndEvent
ms.author: mattployhar
ms.topic: reference
edited: 06/13/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# PIXEndEvent  
  
Defines the end of a user-defined event.   
  
## Syntax  
  
```cpp
void PIXEndEvent(  
         void* context  
)  
```  
  


### Parameters  
  
*context* &nbsp;&nbsp;  
Type: void*  
  
Context for the event, accepts `ID3D12GraphicsCommandList\*`, `ID3D12GraphicsCommandList\*`, and `ID3D12XboxDmaCommandList\*` (Xbox only).  
The *context* associates the PIX marker with the D3D12 object it is set on.
  
### Return value  
  
Type: void  
  
## Remarks  
  
Each call to `PIXEndEvent` must be paired with a corresponding call to [PIXBeginEvent](../tools\tools-console\pix/pix.md). The paired calls to [PIXBeginEvent](../tools\tools-console\pix/pix.md) and `PIXEndEvent` must occur on the same thread.  In the event of mismatched markers, PIX will throw a warning in a timing capture. Mismatched markers will cause an unexpected or unusable rendering of the PIX timeline. 
In a worst case scenario, mismatched event calls may cause PIX to crash.  
  
## Requirements  
  
**Header:** pix3.h
  
**Library:** pixevt.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[PIXBeginEvent](../tools\tools-console\pix/pix.md)  
[PIXEndEvent](../tools\tools-console\pix/pix.md)  
[PIX3](../tools\tools-console\pix/pix.md)  
[PIX (NDA topic)](../tools\tools-console\pix/pix.md)  


