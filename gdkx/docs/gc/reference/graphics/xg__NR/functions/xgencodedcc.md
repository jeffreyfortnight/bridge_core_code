---
author: sdgmiller
title: "XGEncodeDCC (Xbox One family)"
description: "Encodes (compresses) a surface by using delta color compression (DCC)."
ms.assetid: M:Windows.Xbox.NativeReference.XGEncodeDCC(UINT32,void,void@,void@,UINT@,XG_FORMAT,XG_TILE_MODE,XG_DCC_OPTIONS)
kindex: XGEncodeDCC
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGEncodeDCC (Xbox One family)  
  
Encodes (compresses) a surface by using delta color compression (DCC).  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGEncodeDCC(
         UINT32 DataSizeBlocks,
         const void *pSourceData,
         void *pDestData,
         void *pDestKeys,
         UINT *pDestCompressedSizes,
         XG_FORMAT Format,
         XG_TILE_MODE TileMode,
         const XG_DCC_OPTIONS *pDccOptions
)  
```
  
<a id="ID4EG"></a>
  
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
Type: [XG_FORMAT](../enums/xg_format.md)  

The color format of the uncompressed color data.  
  
*TileMode* &nbsp;&nbsp;\_In\_  
Type: [XG_TILE_MODE](../enums/xg_tile_mode.md)  

The tile mode of the uncompressed color data.  
  
*pDccOptions* &nbsp;&nbsp;\_In\_  
Type: [XG_DCC_OPTIONS*](../structs/xg_dcc_options.md)  

The DCC encoding options of the compressed color data.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
  
**XGEncodeDCC** is an implementation of a software DCC encoder suitable for use in tools or off-line compression. It's not a high-performance implementation suitable or intended for use during runtime.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[XGDecodeDCC](./xgdecodedcc_xs.md)


