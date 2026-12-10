---
author: sdgmiller
title: "D3D12XBOX_HISTENCIL_COMPARE_STATE (Xbox One family)"
description: "Stores the state of a comparison, to control how the comparison is done."
kindex: D3D12XBOX_HISTENCIL_COMPARE_STATE
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_HISTENCIL_COMPARE_STATE (Xbox One family)  

Stores the state of a comparison, to control how the comparison is done.   

## Syntax  
  
```cpp
typedef struct D3D12XBOX_HISTENCIL_COMPARE_STATE {  
    D3D12XBOX_HISTENCIL_COMPARE_FUNCTION CompareFunction : 4;  
    UINT CompareValue : 8;  
    UINT CompareMask : 12;  
    BOOL Enabled : 8;  
} D3D12XBOX_HISTENCIL_COMPARE_STATE  
```
  
### Members  
  
*CompareFunction*  
Type: [D3D12XBOX_HISTENCIL_COMPARE_FUNCTION](../enums/d3d12xbox_histencil_compare_function.md)  
  
The comparison function criterion to use.
  
  
*CompareValue*  
Type: UINT  
  
The 8-bit reference value for the comparison function.  
  
*CompareMask*  
Type: UINT  
  
The comparison mask. D3D12XBOX_HISTENCIL_COMPARE_STATE matches a hardware register, so this field is padded out to match the location of the bits in the register. The value in this field is 8-bits.  
  
*Enabled*  
Type: BOOL  
  
Indicates whether 1-bit Hi-Stencil is enabled. D3D12XBOX_HISTENCIL_COMPARE_STATE matches a hardware register, so this field is padded out to match the location of the bits in the register. This field has a 1-bit value.  
  
## Remarks  
  
This structure is a component of the D3D12XBOX_HISTENCIL_CONTROL structure, which is a parameter of ID3D12GraphicsCommandList::SetHiStencilControlX.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

