---
author: joannaleecy
title: "http_call_c (contents)"
description: "Http Call C API"
kindex: http_call_c
ms.topic: article
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# http_call_c  



  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| functions/./enums/xblhttpcallresponsebodytype.md | Defines the response body type when reading the results of an HTTP call. |  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| functions/./functions/xblhttpcallclosehandle.md | Decrements the reference count on the call object. |  
| functions/./functions/xblhttpcallcreate.md | Creates an HTTP call handle. |  
| functions/./functions/xblhttpcallduplicatehandle.md | Duplicates the XblHttpCallHandle object. |  
| functions/./functions/xblhttpcallgetheader.md | Get a response header for the HTTP call for a given header name. |  
| functions/./functions/xblhttpcallgetheaderatindex.md | Gets the response headers at specific zero based index in the HTTP call. |  
| functions/./functions/xblhttpcallgetnetworkerrorcode.md | Get the network error code of the HTTP call. |  
| functions/./functions/xblhttpcallgetnumheaders.md | Gets the number of response headers in the HTTP call. |  
| functions/./functions/xblhttpcallgetplatformnetworkerrormessage.md | Get the platform network error message of the HTTP call. |  
| functions/./functions/xblhttpcallgetrequesturl.md | Gets the request url for the HTTP call. |  
| functions/./functions/xblhttpcallgetresponsebodybytes.md | Get the response body buffer of the HTTP call. |  
| functions/./functions/xblhttpcallgetresponsebodybytessize.md | Get the response body buffer size of the HTTP call. |  
| functions/./functions/xblhttpcallgetresponsestring.md | Get the response body string of the HTTP call. |  
| functions/./functions/xblhttpcallgetstatuscode.md | Get the HTTP status code of the HTTP call response. |  
| functions/./functions/xblhttpcallperformasync.md | Perform an HTTP call using the XblHttpCallHandle. |  
| functions/./functions/xblhttpcallrequestsetheader.md | Set a request header for the HTTP call. |  
| functions/./functions/xblhttpcallrequestsetlonghttpcall.md | Sets a flag which defines the HTTP call as long or not. |  
| functions/./functions/xblhttpcallrequestsetrequestbodybytes.md | Set the request body bytes of the HTTP call. |  
| functions/./functions/xblhttpcallrequestsetrequestbodystring.md | Set the request body string of the HTTP call. |  
| functions/./functions/xblhttpcallrequestsetretryallowed.md | Sets if retry is allowed for this HTTP call. |  
| functions/./functions/xblhttpcallrequestsetretrycacheid.md | ID number of this REST endpoint used to cache the Retry-After header for fast fail. |  
| functions/./functions/xblhttpcallsettracing.md | Enables or disables tracing for this specific HTTP call. |  
  
## Handles  
  
| Handle | Description |  
| --- | --- |  
| functions/./handles/xblhttpcallhandle.md | A handle to an HTTP call. |  


