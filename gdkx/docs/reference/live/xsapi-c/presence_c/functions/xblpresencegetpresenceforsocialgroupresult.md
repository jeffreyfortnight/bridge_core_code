---
author: joannaleecy
title: "XblPresenceGetPresenceForSocialGroupResult"
description: "Get result for an XblPresenceGetPresenceForSocialGroup call."
kindex: XblPresenceGetPresenceForSocialGroupResult
ms.topic: reference
edited: 10/26/2022
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblPresenceGetPresenceForSocialGroupResult  

Get result for an [XblPresenceGetPresenceForSocialGroupAsync](./xblpresencegetpresenceforsocialgroupasync.md) call.  

## Syntax  
  
```cpp
HRESULT XblPresenceGetPresenceForSocialGroupResult(  
         XAsyncBlock* async,  
         XblPresenceRecordHandle* presenceRecordHandles,  
         size_t presenceRecordHandlesCount  
)  
```  
  
### Parameters  
  
*async* &nbsp;&nbsp;\_In\_  
Type: XAsyncBlock*  
  
The AsyncBlock for this operation.  
  
*presenceRecordHandles* &nbsp;&nbsp;\_Out\_  
Type: [XblPresenceRecordHandle*](../handles/xblpresencerecordhandle.md)  
  
A caller allocated array that passes back the record handles result. Each handle will need to be released with [XblPresenceRecordCloseHandle](./xblpresencerecordclosehandle.md) when they are no longer needed.  
  
*presenceRecordHandlesCount* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Size of the handles array. Use [XblPresenceGetPresenceForSocialGroupResultCount](./xblpresencegetpresenceforsocialgroupresultcount.md) to get the count required.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Requirements  
  
**Header:** presence_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[presence_c](../reference\live\xsapi-c\presence_c/presence_c_members.md)  
  
  



