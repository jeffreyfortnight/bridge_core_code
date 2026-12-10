---
author: sdgmiller
title: "XG_VALIDATED_JPEG_DESC (Xbox One family)"
description: "Holds the validation results of a JPEG file stream."
ms.assetid: T:Windows.Xbox.NativeReference.XG_VALIDATED_JPEG_DESC
kindex: XG_VALIDATED_JPEG_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_VALIDATED_JPEG_DESC structure (Xbox One family)  
  
Holds the validation results of a JPEG file stream.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_VALIDATED_JPEG_DESC {  
    XG_FORMAT DecodedFormat;
    UINT32 PixelWidth;
    UINT32 PixelHeight;
    UINT32 UnusedHeadersBytes;
} XG_VALIDATED_JPEG_DESC  
```
  
<a id="membersSection"></a>
  
### Members
  
*DecodedFormat*  
Type: [XG_FORMAT](../enums/xg_format.md)  
  
The decoded format of the JPEG image, as an [XG_FORMAT](../enums/xg_format.md) enumeration constant.  
  
*PixelWidth*  
Type: UINT32  
  
The width of the JPEG image, in pixels.  
  
*PixelHeight*  
Type: UINT32  
  
The height of the JPEG image, in pixels.  
  
*UnusedHeadersBytes*  
Type: UINT32  
  
The unused headers, in bytes.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure holds the validation results of a JPEG file stream for the Xbox Graphics (XG) library. `XG_VALIDATED_JPEG_DESC` is used by the [XGValidateJpegFile](../functions/xgvalidatejpegfile.md) function in the XG library.  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

