---
author: joannaleecy
title: "HCHttpCallRequestSetTimeoutWindow"
description: "Sets the HTTP timeout window in seconds."
kindex: HCHttpCallRequestSetTimeoutWindow
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# HCHttpCallRequestSetTimeoutWindow  

Sets the HTTP timeout window in seconds.  

## Syntax  
  
```cpp
HRESULT HCHttpCallRequestSetTimeoutWindow(  
         HCCallHandle call,  
         uint32_t timeoutWindowInSeconds  
)  
```  
  
### Parameters  
  
*call* &nbsp;&nbsp;\_In\_opt\_  
Type: HCCallHandle  
  
The handle of the HTTP call. Pass nullptr to set the default for future calls  
  
*timeoutWindowInSeconds* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The timeout window in seconds  
  
  
### Return value  
Type: HRESULT
  
Result code for this API operation. Possible values are S_OK, or E_FAIL.
  
## Remarks  
  
This controls how long to spend attempting to retry idempotent service calls before failing.<br /> The default is 20 seconds.<br /><br /> Idempotent service calls are retried when a network error occurs or the server responds <br /> with one of these HTTP status codes:<br /> 408 (Request Timeout)<br /> 429 (Too Many Requests)<br /> 500 (Internal Server Error)<br /> 502 (Bad Gateway)<br /> 503 (Service Unavailable)<br /> 504 (Gateway Timeout)<br /><br /> This must be called prior to calling HCHttpCallPerformAsync.<br />
  
## Requirements  
  
**Header:** httpClient.h
  
**Library:** libHttpClient.GDK.lib
  
## See also  
[httpClient](../reference\live\httpclient\httpclient/httpclient_members.md)  
  
  


