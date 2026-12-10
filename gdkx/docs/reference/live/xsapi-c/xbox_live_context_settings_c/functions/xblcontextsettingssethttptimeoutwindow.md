---
author: joannaleecy
title: "XblContextSettingsSetHttpTimeoutWindow"
description: "Sets the HTTP timeout window in seconds."
kindex: XblContextSettingsSetHttpTimeoutWindow
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
quality: good
ms.date: '08/01/2022'
permissioned-type: public
---

# XblContextSettingsSetHttpTimeoutWindow  

Sets the HTTP timeout window in seconds.  

## Syntax  
  
```cpp
HRESULT XblContextSettingsSetHttpTimeoutWindow(  
         XblContextHandle context,  
         uint32_t timeoutWindowInSeconds  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [XblContextHandle](../../types_c/handles/xblcontexthandle.md)  
  
Xbox live context that the settings are associated with.  
  
*timeoutWindowInSeconds* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The timeout window in seconds. The default is 20 seconds. Set to 0 to turn off retry.  
  
  
### Return value  
Type: HRESULT
  
HRESULT return code for this API operation.
  
## Remarks  
  
This controls how long to spend attempting to retry idempotent service calls before failing.<br /><br /> Idempotent service calls are retried when a network error occurs or the server responds with one of these HTTP status codes:<br /> 408 (Request Timeout)<br /> 429 (Too Many Requests)<br /> 500 (Internal Server Error)<br /> 502 (Bad Gateway)<br /> 503 (Service Unavailable)<br /> 504 (Gateway Timeout)<br />
  
## Requirements  
  
**Header:** xbox_live_context_settings_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[xbox_live_context_settings_c](../reference\live\xsapi-c\xbox_live_context_settings_c/xbox_live_context_settings_c_members.md)  
  
  


