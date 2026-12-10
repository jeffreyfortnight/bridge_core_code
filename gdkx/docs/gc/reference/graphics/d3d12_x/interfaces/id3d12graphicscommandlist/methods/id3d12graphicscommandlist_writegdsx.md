---
author: sdgmiller
title: "WriteGDSX (Xbox One family)"
description: "Writes data to the Global Data Share (GDS)."
kindex:
- ID3D12GraphicsCommandList::WriteGDSX
- WriteGDSX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::WriteGDSX (Xbox One family)  

Writes data to the Global Data Share (GDS).  

## Syntax  
  
```cpp
void WriteGDSX(  
         UINT OffsetDwords,  
         UINT NumDwords,  
         const UINT* pValues,  
         D3D12XBOX_GDS_OPERATION Flags  
)  
```  
  
### Parameters  
  
*OffsetDwords* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The offset, in DWORDs, from address 0 in GDS.  

*NumDwords* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of DWORDs that will limit the amount of GDS used by the shader.  

*pValues* &nbsp;&nbsp;\_In\_  
Type: UINT*  
  
Source data for the GDS data. For information about the lifetime of this data, see [D3D12XBOX_GDS_OPERATION](../../../enums/d3d12xbox_gds_operation.md).  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_GDS_OPERATION](../../../enums/d3d12xbox_gds_operation.md)  
  
Specifies the copy options as a bitwise OR'd combination of the [D3D12XBOX_GDS_OPERATION](../../../enums/d3d12xbox_gds_operation.md) enumeration constants.  
  
### Return value  
Type: void
  
## Remarks  
  
Direct3D 12 does not perform any implicit GDS management, so the entire GDS space is available to the title. The title can partition GDS as appropriate. There are **D3D12XBOX_GDS_SIZE_DWORDS** DWORDs of GDS available for use by a title.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[ReadGDSX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[D3D12XBOX_GDS_OPERATION](../../../enums/d3d12xbox_gds_operation.md)


