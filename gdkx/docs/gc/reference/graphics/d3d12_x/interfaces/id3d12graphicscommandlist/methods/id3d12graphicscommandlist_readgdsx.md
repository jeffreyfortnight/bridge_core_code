---
author: sdgmiller
title: "ReadGDSX (Xbox One family)"
description: "Reads data from GDS."
kindex:
- ID3D12GraphicsCommandList::ReadGDSX
- ReadGDSX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::ReadGDSX (Xbox One family)  

Reads data from Global Data Share (GDS).  

## Syntax  
  
```cpp
void ReadGDSX(  
         UINT OffsetDwords,  
         UINT NumDwords,  
         D3D12_GPU_VIRTUAL_ADDRESS pValues,  
         D3D12XBOX_GDS_OPERATION Flags  
)  
```  
  
### Parameters  
  
*OffsetDwords* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The offset, in DWORDs, from address 0 in GDS.  

*NumDwords* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The maximum amount of GDS, in DWORDs, that shader can use.

*pValues* &nbsp;&nbsp;\_Inout\_  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  
  
Destination pointer for the GDS data. The title must track the lifetime of this pointer and ensure that it's mapped to the GPU memory when the GPU writes the GDS contents to it.

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_GDS_OPERATION](../../../enums/d3d12xbox_gds_operation.md)  
  
Options for copying, as a bitwise-OR'd combination of the **D3D12XBOX_GDS_OPERATION**(d3d12xbox_gds_operation.md) enumeration constants.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[WriteGDSX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)
  


