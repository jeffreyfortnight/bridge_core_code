---
author: joannaleecy
title: "HCHttpCallRequestGetRequestBodyString"
description: "Get the request body bytes of the HTTP call."
kindex: HCHttpCallRequestGetRequestBodyString
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# HCHttpCallRequestGetRequestBodyString  

Get the request body bytes of the HTTP call.  

## Syntax  
  
```cpp
HRESULT HCHttpCallRequestGetRequestBodyString(  
         HCCallHandle call,  
         const char** requestBody  
)  
```  
  
### Parameters  
  
*call* &nbsp;&nbsp;\_In\_  
Type: HCCallHandle  
  
The handle of the HTTP call.  
  
*requestBody* &nbsp;&nbsp;\_Outptr\_  
Type: char**  
  
The UTF-8 encoded request body of the HTTP call.  
  
  
### Return value  
Type: HRESULT
  
Result code for this API operation. Possible values are S_OK, E_INVALIDARG, or E_FAIL.
  
## Requirements  
  
**Header:** httpProvider.h
  
**Library:** libHttpClient.GDK.lib
  
## See also  
[httpProvider](../reference\live\httpclient\httpprovider/httpprovider_members.md)  
  
  


