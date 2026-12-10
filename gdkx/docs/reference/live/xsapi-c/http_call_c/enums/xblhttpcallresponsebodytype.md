---
author: joannaleecy
title: "XblHttpCallResponseBodyType"
description: "Defines the response body type when reading the results of an HTTP call."
kindex: XblHttpCallResponseBodyType
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblHttpCallResponseBodyType  

Defines the response body type when reading the results of an HTTP call.    

## Syntax  
  
```cpp
enum class XblHttpCallResponseBodyType  : uint32_t  
{  
    String,  
    Vector  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| String | Read results as string. |  
| Vector | Read results as vector. |  
  
## Requirements  
  
**Header:** http_call_c.h
  
## See also  
[http_call_c](../reference\live\xsapi-c\http_call_c/http_call_c_members.md)  
  
  


