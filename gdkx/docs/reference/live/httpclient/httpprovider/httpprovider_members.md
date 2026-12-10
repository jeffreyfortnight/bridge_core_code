---
author: joannaleecy
title: "httpProvider (contents)"
description: "HttpProvider API"
kindex: httpProvider
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# httpProvider  



  
## Functions  
  
| Function | Description |  
| --- | --- |  
| functions/./functions/hcgethttpcallperformfunction.md | Returns the current HCCallPerformFunction callback which implements the HTTP perform function on the current platform. |  
| functions/./functions/hcgetwebsocketfunctions.md | Gets the functions that implement the WebSocket functions. |  
| functions/./functions/hchttpcallgetcontext.md | Gets the context pointer attached to this call object. |  
| functions/./functions/hchttpcallrequestgetheader.md | Get a request header for the HTTP call for a given header name. |  
| functions/./functions/hchttpcallrequestgetheaderatindex.md | Gets the request headers at specific zero based index in the HTTP call. |  
| functions/./functions/hchttpcallrequestgetnumheaders.md | Gets the number of request headers in the HTTP call. |  
| functions/./functions/hchttpcallrequestgetrequestbodybytes.md | Get the request body bytes of the HTTP call. |  
| functions/./functions/hchttpcallrequestgetrequestbodyreadfunction.md | Get the function used by the HTTP call to read the request body |  
| functions/./functions/hchttpcallrequestgetrequestbodystring.md | Get the request body bytes of the HTTP call. |  
| functions/./functions/hchttpcallrequestgetretryallowed.md | Gets if retry is allowed for this HTTP call. |  
| functions/./functions/hchttpcallrequestgetretrycacheid.md | Gets the ID number of this REST endpoint used to cache the Retry-After header for fast fail. |  
| functions/./functions/hchttpcallrequestgetretrydelay.md | Gets the HTTP retry delay in seconds. The default and minimum delay is 2 seconds. |  
| functions/./functions/hchttpcallrequestgettimeout.md | Gets the timeout for this HTTP call. |  
| functions/./functions/hchttpcallrequestgettimeoutwindow.md | Sets the HTTP timeout window in seconds. |  
| functions/./functions/hchttpcallrequestgeturl.md | Gets the url and method for the HTTP call. |  
| functions/./functions/hchttpcallresponseappendresponsebodybytes.md | Appends to the response body byte buffer of the HTTP call. If a custom write callback was previously set on this call handle using HCHttpCallResponseSetResponseBodyWriteFunction, this operation will fail as these are mutually exclusive. |  
| functions/./functions/hchttpcallresponsesetheader.md | Set a response header for the HTTP call. |  
| functions/./functions/hchttpcallresponsesetheaderwithlength.md | Set a response header for the HTTP call. |  
| functions/./functions/hchttpcallresponsesetnetworkerrorcode.md | Set the network error code of the HTTP call. |  
| functions/./functions/hchttpcallresponsesetplatformnetworkerrormessage.md | Set the platform network error message of the HTTP call. |  
| functions/./functions/hchttpcallresponsesetresponsebodybytes.md | Set the response body byte buffer of the HTTP call. If a custom write callback was previously set on this call handle using HCHttpCallResponseSetResponseBodyWriteFunction, this operation will fail as these are mutually exclusive. |  
| functions/./functions/hchttpcallresponsegetresponsebodywritefunction.md | Get the function used by the HTTP call to write the response body. |  
| functions/./functions/hchttpcallresponsesetstatuscode.md | Set the HTTP status code of the HTTP call response. |  
| functions/./functions/hchttpcallsetcontext.md | Sets the context pointer attached to this call object. |  
| functions/./functions/hcsethttpcallperformfunction.md | Optionally allows the caller to implement the HTTP perform function. |  
| functions/./functions/hcsetwebsocketfunctions.md | Optionally allows the caller to implement the WebSocket functions. |  
| functions/./functions/hcwebsocketgetheader.md | Get a header for the WebSocket. |  
| functions/./functions/hcwebsocketgetheaderatindex.md | Gets the headers at specific zero based index in the WebSocket. |  
| functions/./functions/hcwebsocketgetnumheaders.md | Gets the number of headers in the WebSocket. |  
| functions/./functions/hcwebsocketgetproxyuri.md | Get the proxy URI for the WebSocket. |  


