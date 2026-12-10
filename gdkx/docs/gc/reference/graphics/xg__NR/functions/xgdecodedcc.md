---
author: sdgmiller
title: "XGDecodeDCC (Xbox One family)"
description: "Decodes (decompresses) a delta color compressed surface."
ms.assetid: M:Windows.Xbox.NativeReference.XGDecodeDCC(UINT32,void,void,void@,XG_FORMAT,XG_TILE_MODE,XG_DCC_OPTIONS)
kindex: XGDecodeDCC
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGDecodeDCC (Xbox One family)  
  
Decodes (decompresses) a delta color&ndash;compressed surface.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGDecodeDCC(
         UINT32 DataSizeBlocks,
         const void *pSourceData,
         const void *pSourceKeys,
         void *pDestData,
         XG_FORMAT Format,
         XG_TILE_MODE TileMode,
         const XG_DCC_OPTIONS *pDccOptions
)  
```
  
<a id="ID4EG"></a>
  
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
Type: [XG_FORMAT](../enums/xg_format.md)  

The color format of the decompressed color data.  
  
*TileMode* &nbsp;&nbsp;\_In\_  
Type: [XG_TILE_MODE](../enums/xg_tile_mode.md)  

The tile mode of the decompressed color data.  
  
*pDccOptions* &nbsp;&nbsp;\_In\_  
Type: [XG_DCC_OPTIONS*](../structs/xg_dcc_options.md)  

Specifies the DCC encoding options of the decompressed color data.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: HRESULT

Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
  
**XGDecodeDCC** is an implementation of a software DCC decoder suitable for use in tools or in off-line decompression. It's not a high-performance implementation suitable or intended for use during runtime.  
  
<a id="ID4EWC"></a>
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[XGEncodeDCC](./xgencodedcc_xs.md)  


