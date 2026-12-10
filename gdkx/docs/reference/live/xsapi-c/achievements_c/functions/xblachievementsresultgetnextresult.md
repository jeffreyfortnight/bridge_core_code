---
author: joannaleecy
title: "XblAchievementsResultGetNextResult"
description: "Get XblAchievementsResultHandle from an XblAchievementsResultGetNextAsync call."
kindex: XblAchievementsResultGetNextResult
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblAchievementsResultGetNextResult  

Get XblAchievementsResultHandle from an XblAchievementsResultGetNextAsync call.  

## Syntax  
  
```cpp
HRESULT XblAchievementsResultGetNextResult(  
         XAsyncBlock* async,  
         XblAchievementsResultHandle* result  
)  
```  
  
### Parameters  
  
*async* &nbsp;&nbsp;\_In\_  
Type: XAsyncBlock*  
  
The same AsyncBlock that passed to XblAchievementsResultGetNextAsync.  
  
*result* &nbsp;&nbsp;\_Out\_  
Type: [XblAchievementsResultHandle*](../handles/xblachievementsresulthandle.md)  
  
Returns the next achievement result handle. Note that this is a separate handle than the one passed to the XblAchievementsResultGetNextAsync API. Each result handle must be closed separately.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Requirements  
  
**Header:** achievements_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[achievements_c](../reference\live\xsapi-c\achievements_c/achievements_c_members.md)  
  
  


