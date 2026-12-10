---
author: joannaleecy
title: "HCTraceImplSetAreaVerbosity"
description: "Set the verbosity level of an trace area."
kindex: HCTraceImplSetAreaVerbosity
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# HCTraceImplSetAreaVerbosity  

Set the verbosity level of an trace area.  

## Syntax  
  
```cpp
void HCTraceImplSetAreaVerbosity(  
         HCTraceImplArea* area,  
         HCTraceLevel verbosity  
)  
```  
  
### Parameters  
  
*area* &nbsp;&nbsp;  
Type: HCTraceImplArea*  
  
The trace area.  
  
*verbosity* &nbsp;&nbsp;  
Type: [HCTraceLevel](../enums/hctracelevel.md)  
  
The verbosity level.  
  
  
### Return value  
Type: void
  
This should be accessed through macros, such as HC_TRACE_SET_VERBOSITY, rather than called directly.
  
## Requirements  
  
**Header:** trace.h
  
**Library:** libHttpClient.GDK.lib
  
## See also  
[trace](../reference\live\httpclient\trace/trace_members.md)  
  
  


