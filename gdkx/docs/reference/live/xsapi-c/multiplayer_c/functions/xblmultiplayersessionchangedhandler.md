---
author: joannaleecy
title: "XblMultiplayerSessionChangedHandler"
description: "A callback method to be called when a session changes."
kindex: XblMultiplayerSessionChangedHandler
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerSessionChangedHandler  

A callback method to be called when a session changes.  

## Syntax  
  
```cpp
void XblMultiplayerSessionChangedHandler(  
         void* context,  
         XblMultiplayerSessionChangeEventArgs args  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_opt\_  
Type: void*  
  
Caller context to be passed the handler.  
  
*args* &nbsp;&nbsp;\_In\_  
Type: [XblMultiplayerSessionChangeEventArgs](../structs/xblmultiplayersessionchangeeventargs.md)  
  
Arguments to be passed the handler.  
  
  
### Return value  
Type: void
  

  
## Requirements  
  
**Header:** multiplayer_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  


