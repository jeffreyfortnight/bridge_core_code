---
author: M-Stahl
title: "XMEM_OPTION"
description: "Specifies the type and value of a memory option."
kindex: XMEM_OPTION
ms.author: mikester
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMEM_OPTION  

Specifies the type and value of a memory option.    

## Syntax  
  
```cpp
typedef struct XMEM_OPTION {  
    XMEM_OPTIONS Option;  
    union  
    {  
        BOOL Bool;  
        UINT64 Int;  
        PVOID Pointer;  
    } u;  
} XMEM_OPTION  
```
  
### Members  
  
*Option*  
Type: [XMEM_OPTIONS](../enums/xmem_options.md)  
  
The option type to apply a setting for.
  
*Bool*  
Type: BOOL  
  
The BOOL value to set if Type specifies a Bool parameter.
  
*Int*  
Type: UINT64  
  
The Int value to set if Type specifies an Int parameter.
  
*Pointer*  
Type: PVOID  
  
The pointer value to set if Type specifies a Pointer parameter.

## Remarks  

*XMEM_OPTION* is used with [XMemSetOption](../functions/xmemsetoption.md) to specify a configuration option and value to set.
  
## Requirements  
  
**Header:** xmem.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xmem](../reference\system\xmem/xmem_members.md)  

  
  

