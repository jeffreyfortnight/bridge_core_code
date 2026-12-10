---
author: joannaleecy
title: "XblMultiplayerQuerySessionsResult"
description: "Gets the results of a session query."
kindex: XblMultiplayerQuerySessionsResult
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerQuerySessionsResult  

Gets the results of a session query.  

## Syntax  
  
```cpp
HRESULT XblMultiplayerQuerySessionsResult(  
         XAsyncBlock* async,  
         size_t sessionCount,  
         XblMultiplayerSessionQueryResult* sessions  
)  
```  
  
### Parameters  
  
*async* &nbsp;&nbsp;\_In\_  
Type: XAsyncBlock*  
  
The AsyncBlock for this operation.  
  
*sessionCount* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
The number of sessions that matched the query. Use [XblMultiplayerQuerySessionsResultCount](./xblmultiplayerquerysessionsresult.md) to get the count required.  
  
*sessions* &nbsp;&nbsp;\_Out\_writes\_(sessionCount)  
Type: [XblMultiplayerSessionQueryResult*](../structs/xblmultiplayersessionqueryresult.md)  
  
A caller allocated array to pass back the session query results.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Requirements  
  
**Header:** multiplayer_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  



