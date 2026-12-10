---
author: joannaleecy
title: "HCHttpCallResponseSetPlatformNetworkErrorMessage"
description: "Set the platform network error message of the HTTP call."
kindex: HCHttpCallResponseSetPlatformNetworkErrorMessage
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# HCHttpCallResponseSetPlatformNetworkErrorMessage  

Set the platform network error message of the HTTP call.  

## Syntax  
  
```cpp
HRESULT HCHttpCallResponseSetPlatformNetworkErrorMessage(  
         HCCallHandle call,  
         const char* platformNetworkErrorMessage  
)  
```  
  
### Parameters  
  
*call* &nbsp;&nbsp;\_In\_  
Type: HCCallHandle  
  
The handle of the HTTP call.  
  
*platformNetworkErrorMessage* &nbsp;&nbsp;\_In\_z\_  
Type: char*  
  
The platform specific network error message of the HTTP call to be used for logging / debugging.  
  
  
### Return value  
Type: HRESULT
  
Result code for this API operation. Possible values are S_OK, E_INVALIDARG, or E_FAIL.
  
## Requirements  
  
**Header:** httpProvider.h
  
**Library:** libHttpClient.GDK.lib
  
## See also  
[httpProvider](../reference\live\httpclient\httpprovider/httpprovider_members.md)  
  
  


