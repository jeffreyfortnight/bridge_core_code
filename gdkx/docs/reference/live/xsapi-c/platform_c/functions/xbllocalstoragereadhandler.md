---
author: joannaleecy
title: "XblLocalStorageReadHandler"
description: "Invoked by XSAPI to request the client to perform a local storage read operation."
kindex: XblLocalStorageReadHandler
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblLocalStorageReadHandler  

Invoked by XSAPI to request the client to perform a local storage read operation.  

## Syntax  
  
```cpp
void XblLocalStorageReadHandler(  
         void* context,  
         XblClientOperationHandle operation,  
         XblUserHandle user,  
         const char* key  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_opt\_  
Type: void*  
  
Optional pointer to data used by the event handler.  
  
*operation* &nbsp;&nbsp;\_In\_  
Type: [XblClientOperationHandle](../handles/xblclientoperationhandle.md)  
  
The handle for this operation.  
  
*user* &nbsp;&nbsp;\_In\_  
Type: XblUserHandle  
  
The user for which XSAPI is requesting the read.  
  
*key* &nbsp;&nbsp;\_In\_z\_  
Type: char*  
  
Identifies the data being read.  
  
  
### Return value  
Type: void
  

  
## Remarks  
  
When the operation is complete, XblLocalStorageReadComplete should be called. Apart from context, all parameters are owned by XSAPI and are guaranteed to be valid until the operation is complete. If the requested key is not found, the client should complete with XblClientOperationResult::Success and no data.
  
## Requirements  
  
**Header:** platform_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[platform_c](../reference\live\xsapi-c\platform_c/platform_c_members.md)  
  
  


