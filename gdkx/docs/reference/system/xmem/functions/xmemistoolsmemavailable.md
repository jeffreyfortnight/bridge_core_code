---
author: M-Stahl
title: "XMemIsToolsMemAvailable"
description: "Indicates whether tools memory is available."
kindex: XMemIsToolsMemAvailable
ms.author: mikester
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemIsToolsMemAvailable
  
Indicates whether tools memory is available.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemIsToolsMemAvailable(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if tools memory is available in profiling mode; otherwise, `FALSE`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
When Profiling Mode is enabled, extra memory is made available to your title that can be used during development for anything from game engine tools to unoptimized game assets. For more information about Profiling Mode, see [Profiling Mode](../gdk-dev\console-dev\debug\overviews/profiling-mode.md).  
  
This function indicates whether tooling memory has been configured for your title in Profiling Mode and is available for use. For more information about configuring and accessing extra memory during development, see [Configuring memory for your title and dev kit](../features\console\memory/system-memory-tooling.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Memory](../features\console\memory/system-memory-overview.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


