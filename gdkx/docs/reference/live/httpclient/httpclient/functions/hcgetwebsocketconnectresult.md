---
author: joannaleecy
title: "HCGetWebSocketConnectResult"
description: "Gets the result for HCGetWebSocketConnectResult."
kindex: HCGetWebSocketConnectResult
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# HCGetWebSocketConnectResult  

Gets the result for HCGetWebSocketConnectResult.  

## Syntax  
  
```cpp
HRESULT HCGetWebSocketConnectResult(  
         XAsyncBlock* asyncBlock,  
         WebSocketCompletionResult* result  
)  
```  
  
### Parameters  
  
*asyncBlock* &nbsp;&nbsp;\_Inout\_  
Type: XAsyncBlock*  
  
The XAsyncBlock that defines the async operation.  
  
*result* &nbsp;&nbsp;\_In\_  
Type: [WebSocketCompletionResult*](../structs/websocketcompletionresult.md)  
  
Pointer to the result payload.  
  
  
### Return value  
Type: HRESULT
  
Result code for this API operation. Possible values are S_OK, E_INVALIDARG, E_OUTOFMEMORY, or E_FAIL.
  
## Requirements  
  
**Header:** httpClient.h
  
**Library:** libHttpClient.GDK.lib
  
## See also  
[httpClient](../reference\live\httpclient\httpclient/httpclient_members.md)  
  
  


