---
author: sdgmiller
title: "ID3D12GraphicsCommandList::Wait64BitValueX (Xbox One family)"
description: "Waits on the 64-bit value at a specified source location in memory, to satisfy a comparison condition."
kindex:
- ID3D12GraphicsCommandList::Wait64BitValueX
- Wait64BitValueX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::Wait64BitValueX (Xbox One family)  

Waits on the 64-bit value at a specified source location in memory, to satisfy a comparison condition.  

## Syntax  
  
```cpp
void Wait64BitValueX(  
         D3D12_GPU_VIRTUAL_ADDRESS Address,  
         D3D12_COMPARISON_FUNC ComparisonFunction,  
         UINT64 ReferenceValue,  
         D3D12XBOX_WAIT_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Address* &nbsp;&nbsp;\_In\_  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
The base address of graphics memory that contains the evaluation value for the wait. The address must be 8-byte aligned.  

*ComparisonFunction* &nbsp;&nbsp;\_In\_  
Type: [D3D12_COMPARISON_FUNC](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_comparison_func)  
  
A **D3D12_COMPARISON_FUNC** enumeration constant that specifies the function to use as the basis for the wait condition.

The value at the *Address* memory location is tested against *ReferenceValue* by using this function. Waits performed by using the PFP engine can employ only a *ComparisonFunction* of **D3D12_COMPARISON_FUNC_GREATER_EQUAL**.  

*ReferenceValue* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
The value to use as the comparison basis for the wait.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_WAIT_FLAGS](../../../enums/d3d12xbox_wait_flags.md)  
  
An optional set of bitwise-OR'd combination of **D3D12XBOX_WAIT_FLAGS** enumeration constants that specify which engine to use to perform the wait:

* **D3D12XBOX_WAIT_FLAG_NONE** performs the wait by using the Micro-Engine (ME).  
* **D3D12XBOX_WAIT_FLAG_SELECT_ENGINE_PFP** performs the wait by using the pre-fetch parser (PFP) engine.  
  
### Return value

Type: void
  
## Remarks  
  
A wait is satisfied when ((Value-at-*Address* & *MaskValue*) &lt;*ComparisonFunction*> *ReferenceValue*) evaluates as **true**.  
  
> **Note:**    
> Failure to satisfy the wait condition causes the GPU to hang the GPU. Issue waits carefully.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[Wait32BitValueX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[Write64BitValueBottomOfPipeX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


