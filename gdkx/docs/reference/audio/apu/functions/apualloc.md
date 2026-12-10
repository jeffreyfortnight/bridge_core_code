---
author: M-Stahl
title: "ApuAlloc"
description: "Allocates APU physical memory."
kindex: ApuAlloc
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ApuAlloc  

Allocates APU physical memory.  

## Syntax  
  
```cpp
HRESULT ApuAlloc(  
         void** virtualAddress,  
         APU_ADDRESS* physicalAddress,  
         UINT32 sizeInBytes,  
         UINT32 alignmentInBytes = 4,  
         UINT32 flags = APU_ALLOC_CACHED  
)  
```  
  
### Parameters  
  
*virtualAddress* &nbsp;&nbsp;\_Result\_nullonfailure\_ \_Outptr\_result\_bytebuffer\_(sizeInBytes)  
Type: void**  
  
Virtual address returned.  

*physicalAddress* &nbsp;&nbsp;\_Result\_zeroonfailure\_ \_Out\_opt\_  
Type: APU_ADDRESS*  
  
`APU_ADDRESS` returned; for use with the APU.

*sizeInBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Size of the allocation, in bytes.  

*alignmentInBytes* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Alignment, in bytes. Must be a power of 2 and greater than or equal to 4.

*flags*  
Type: UINT32  
  
Allocation flag: `APU_ALLOC_CACHED` or `APU_ALLOC_NONCACHED`.

### Return value
Type: HRESULT
  
This method can return the following values:  

| Return code | Description |  
| :--- | :--- |  
| S_OK | Success |  
| E_INVALIDARG | Invalid argument, such as virtual address == nullptr, size == 0, alignment == 0, (alignment & 0x3) != 0, (alignment & (alignment - 1)) != 0, or an invalid flags value |  
| E_OUTOFMEMORY | Memory allocation failure |  
  
## Remarks  
  
The virtual and physical addresses that are returned represent different views of the same address space. Freeing one invalidates the other. To free an allocation, use [ApuFree](./apufree.md).
  
## Requirements  
  
**Header:** apu.h
  
**Library:** acphal.lib  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  

## Conceptual documentation

- [XMA2 overview](../features\console\audio\overviews/xma2-overview.md)

## See also  
[ApuFree](./apufree.md)  
[APU](../reference\audio\xapu/xapu_members.md)  
  



