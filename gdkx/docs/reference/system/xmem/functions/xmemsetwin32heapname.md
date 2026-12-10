---
author: dannych
title: "XMemSetWin32HeapName"
description: "XMemSetWin32HeapName API documentation"
kindex: XMemSetWin32HeapName
ms.author: mikester
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemSetWin32HeapName  

Sets the name of a Win32 Heap

## Syntax  

```cpp
BOOL XMemSetWin32HeapName(
  HANDLE Heap,
  PCSTR Buffer,
  SIZE_T SizeOfBuffer
)
```

### Parameters  

*Heap* &nbsp;&nbsp;\_In\_  
Type: HANDLE  

Heap Handle

*Buffer* &nbsp;&nbsp;\_In\_  
Type: PCSTR  

Buffer containing the name to set

*SizeOfBuffer* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  

Size in bytes of Buffer

### Return value
Type: BOOL
  
On success XMemSetWin32HeapName returns TRUE. If the function fails, the return value is FALSE.  To get extended error information, call <a href="https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx">GetLastError</a>.  

## Remarks  

The heap name is limited to 8 characters not including the NULL terminator.  XMemSetWin32HeapName will truncate the supplied name at the character limit.

## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  

## See also  

[xmem members](../reference\system\xmem/xmem_members.md)  

