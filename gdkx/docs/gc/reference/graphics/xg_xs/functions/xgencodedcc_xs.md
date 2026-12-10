---
author: sdgmiller
title: "XGEncodeDCC (Xbox Series consoles)"
description: "Encodes (compresses) a surface by using delta color compression (DCC)."
kindex: XGEncodeDCC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGEncodeDCC (Xbox Series consoles)  

Encodes (compresses) a surface by using delta color compression (DCC).  

## Syntax  
  
```cpp
HRESULT XGEncodeDCC(  
         UINT32 DataSizeBlocks,  
         const void* pSourceData,  
         void* pDestData,  
         void* pDestKeys,  
         UINT* pDestCompressedSizes,  
         XG_FORMAT Format,  
         XG_SWIZZLE_MODE SwizzleMode,  
         XG_RESOURCE_DIMENSION Dimension,  
         const XG_DCC_OPTIONS* pDccOptions  
)  
```  
  
### Parameters  
  
*DataSizeBlocks* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The number of 256-byte blocks of color data that are specified in *pSourceData* and are to be compressed.    
  
*pSourceData* &nbsp;&nbsp;\_In\_reads\_bytes\_(DataSizeBlocks*XG\_DCC\_BLOCK\_SIZE\_BYTES)  
Type: void*  
  
The address of a buffer that contains the color data to be compressed. The size of the buffer is 256 bytes multiplied by *DataSizeBlocks*.  
  
*pDestData* &nbsp;&nbsp;\_Out\_writes\_bytes\_(DataSizeBlocks*XG\_DCC\_BLOCK\_SIZE\_BYTES)  
Type: void*  
  
The address of the buffer where encoded (compressed) color data will be stored. The buffer's size should be same as that of the buffer specified in *pSourceData*: 256 bytes multiplied by *DataSizeBlocks*. However, the compressed data might not fill each 256-byte block. 
  
*pDestKeys* &nbsp;&nbsp;\_Out\_writes\_bytes\_(DataSizeBlocks)  
Type: void*  
  
The address of the buffer where DCC key values will be stored: one byte per compressed block. The size of the buffer should be *DataSizeBlocks*.  
  
*pDestCompressedSizes* &nbsp;&nbsp;\_Out\_writes\_opt\_(DataSizeBlocks)  
Type: UINT*  
  
Optional. The address of the buffer where the compressed-data size of each encoded block is stored: one UINT value per block. If null, these optional values are not stored.   
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The color format of the uncompressed color data.  
  
*SwizzleMode* &nbsp;&nbsp;\_In\_  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The swizzle mode of the uncompressed color data.  
  
*Dimension* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DIMENSION](../../xg__NR/enums/xg_resource_dimension.md)  
  
The resource dimension of the color data.    
  
*pDccOptions* &nbsp;&nbsp;\_In\_  
Type: [XG_DCC_OPTIONS*](../../xg__NR/structs/xg_dcc_options.md)  
  
The DCC encoding options of the compressed color data.  
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Remarks  
  
**XGEncodeDCC** is an implementation of a software DCC encoder suitable for use in tools or off-line compression. It's not a high-performance implementation suitable or intended for use during runtime.  
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

