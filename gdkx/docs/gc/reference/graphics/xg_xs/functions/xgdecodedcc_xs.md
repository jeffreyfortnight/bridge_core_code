---
author: sdgmiller
title: "XGDecodeDCC (Xbox Series consoles)"
description: "Decodes (decompresses) a delta color&ndash;compressed surface."
kindex: XGDecodeDCC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGDecodeDCC (Xbox Series consoles)  

Decodes (decompresses) a delta color&ndash;compressed surface.

## Syntax  
  
```cpp
HRESULT XGDecodeDCC(  
         UINT32 DataSizeBlocks,  
         const void* pSourceData,  
         const void* pSourceKeys,  
         void* pDestData,  
         XG_FORMAT Format,  
         XG_SWIZZLE_MODE SwizzleMode,  
         XG_RESOURCE_DIMENSION Dimension,  
         const XG_DCC_OPTIONS* pDccOptions  
)  
```  
  
### Parameters  
  
*DataSizeBlocks* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The number of 256-byte blocks of compressed color data in *pSourceData*.     
  
*pSourceData* &nbsp;&nbsp;\_In\_reads\_bytes\_(DataSizeBlocks*XG\_DCC\_BLOCK\_SIZE\_BYTES)  
Type: void*  
  
The address of a buffer that contains delta color&ndash;compressed color values. The size of the buffer is 256 bytes multiplied by *DataSizeBlocks*.    
  
*pSourceKeys* &nbsp;&nbsp;\_In\_reads\_bytes\_(DataSizeBlocks)  
Type: void*  
  
The address of a buffer that contains DCC key values, one byte per compressed block. The size of the buffer is *DataSizeBlocks*.     
  
*pDestData* &nbsp;&nbsp;\_Out\_writes\_bytes\_(DataSizeBlocks*XG\_DCC\_BLOCK\_SIZE\_BYTES)  
Type: void*  
  
The address of the buffer where decoded (decompressed) color data will be stored. The buffer's size should be same as that of the buffer specified in *pSourceData*: 256 bytes multiplied by *DataSizeBlocks*.  
  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../../xg__NR/enums/xg_format.md)  
  
The color format of the decompressed color data.   
  
*SwizzleMode* &nbsp;&nbsp;\_In\_  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The swizzle mode of the decompressed color data.  
  
*Dimension* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DIMENSION](../../xg__NR/enums/xg_resource_dimension.md)  
  
The resource dimension of the compressed source data.  
  
*pDccOptions* &nbsp;&nbsp;\_In\_  
Type: [XG_DCC_OPTIONS*](../../xg__NR/structs/xg_dcc_options.md)  
  
Specifies the DCC encoding options of the decompressed color data.   
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    

## Remarks

**XGDecodeDCC** is an implementation of a software DCC decoder suitable for use in tools or in off-line decompression. It's not a high-performance implementation suitable or intended for use during runtime.
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

