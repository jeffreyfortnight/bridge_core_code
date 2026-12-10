---
author: M-Stahl
title: "XMemVirtualQuery"
description: "Retrieves information about a range of pages in the virtual address space of the calling process."
kindex: XMemVirtualQuery
ms.author: dannych
ms.topic: reference
edited: 06/04/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemVirtualQuery
  
Retrieves information about a range of pages in the virtual address space of the calling process.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
BOOL XMemVirtualQuery(  
         HANDLE Process,  
         PVOID Address,  
         PXMEM_BASIC_INFORMATION Buffer  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Process* &nbsp;&nbsp;\_In\_  
Type: HANDLE  
  
A process handle, typically obtained by calling [GetCurrentProcess](/windows/desktop/api/processthreadsapi/nf-processthreadsapi-getcurrentprocess).  
  
*Address* &nbsp;&nbsp;\_In\_opt\_  
Type: PVOID  
  
A pointer to the base address of the region of pages to be queried. This value is rounded down to the next page boundary. If this parameter is set to an address above the highest memory address accessible to the process, the function fails with an error code set to **ERROR_INVALID_PARAMETER**.  
  
*Buffer* &nbsp;&nbsp;\_Out\_  
Type: PXMEM_BASIC_INFORMATION  
  
A pointer to a [XMEM_BASIC_INFORMATION](../structs/xmem_basic_information.md) structure in which information about the specified page range is returned.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: BOOL  
  
Returns `TRUE` if successful; otherwise, `FALSE`. To get extended error information, call [GetLastError](https://msdn.microsoft.com/library/windows/desktop/ms679360(v=vs.85).aspx).  
  
<a id="remarksSection"></a>
  
## Remarks
  
Tools can pass the handle to a remote process, to query the title from outside of the current process.  
  
If the queried region of memory has an optional four-character code tag associated with it, the tag is included in the `TagFourCC` field and encoded as a 24-bit representation in the `TagCode` field of the `XMEM_BASIC_INFORMATION` structure returned in `Buffer`. Otherwise, the `TagFourCC` field is filled with NULL values and the `TagCode` field should be ignored. For more information about tags, see [XMemVirtualAlloc](./xmemvirtualalloc.md).  

Example: To compute the total memory usage for the memory that is allocated by a direct call to 'XMemVirtualAlloc', a combination of 'XMemSetOption' and 'XMemVirtualQuery' is needed.  

```cpp
// To enable commit tracking
XMEM_OPTION option;
option.Option = eXMEMOPT_XMEMALLOCDEFAULT_TAG_VIRTUALALLOC;
option.u.Bool = TRUE;
XMemSetOption(option);

// To query the total commit
SIZE_T address = 0;
SIZE_T commitSize = 0;
XMEM_BASIC_INFORMATION info; = {};
while (XMemVirtualQuery(GetCurrentProcess(), (PVOID)address, &info))
{
        if ((info.State & MEM_COMMIT) &&
                (*(PDWORD)(info.TagFourCC) == *(PDWORD)("XmVA"))) {

                commitSize += info.RegionSize;
        }

        address += info.RegionSize;
}
```
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Library:** xmem.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XMEM_BASIC_INFORMATION](../structs/xmem_basic_information.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


