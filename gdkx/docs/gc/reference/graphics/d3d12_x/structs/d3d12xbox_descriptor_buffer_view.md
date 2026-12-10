---
author: sdgmiller
title: "D3D12XBOX_DESCRIPTOR_BUFFER_VIEW (Xbox One family)"
description: "Don't use; internal use only. An opaque structure for the Xbox One&ndash;native GPU buffer descriptor."
kindex: D3D12XBOX_DESCRIPTOR_BUFFER_VIEW
ms.author: mattbron
ms.topic: reference-internal
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DESCRIPTOR_BUFFER_VIEW (Xbox One family)  

Don't use; internal use only. An opaque structure for the Xbox One&ndash;native GPU buffer descriptor.  

## Syntax  

```cpp
typedef struct D3D12XBOX_DESCRIPTOR_BUFFER_VIEW {  
    union  
    {  
        __m128i Oword;  
        UINT64 Qword[D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_QWORDS];  
        UINT32 Dword[D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_DWORDS];  
    };  
    const UINT32 D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_BYTES;  
} D3D12XBOX_DESCRIPTOR_BUFFER_VIEW  
```

### Members  

*Oword*  
Type: __m128i  

Descriptor for OWORDs (octo-words).  

*Qword*  
Type: UINT64[D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_QWORDS]  

Descriptor for QWORDs (quad-words).  

*Dword*  
Type: UINT32[D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_DWORDS]  

Descriptor for DWORDs (double-words).  

*D3D12XBOX_DESCRIPTOR_BUFFER_VIEW_SIZE_IN_BYTES*  
Type: const UINT32  

The size of this structure instance, in bytes.  

## Remarks  

Don't use **D3D12XBOX_DESCRIPTOR_BUFFER_VIEW** in your code. This structure is an internal member of **ID3D12Resource** and is declared in the header, for use in inline functions in the header.

**D3D12XBOX_DESCRIPTOR_BUFFER_VIEW** structure serves as an opaque structure for the Xbox One&ndash;native GPU buffer descriptor.



## Requirements  

**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

