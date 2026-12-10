---
author: sdgmiller
title: "XGValidateJpegFile (Xbox One family)"
description: "Validates a JPEG file for hardware decoding."
ms.assetid: M:Windows.Xbox.NativeReference.XGValidateJpegFile(void,UINT32,XG_VALIDATED_JPEG_DESC@)
kindex: XGValidateJpegFile
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGValidateJpegFile (Xbox One family)  
  
Validates a JPEG file for hardware decoding. 
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT XGValidateJpegFile(
         const void *pJpegFileBuffer,
         UINT32 JpegFileBufferSizeBytes,
         XG_VALIDATED_JPEG_DESC *pDesc
)  
```
  
<a id="parametersSection"></a>
  
### Parameters
  
*pJpegFileBuffer*  
Type: void\*
  
\[in\] The JPEG file buffer, as a `void` pointer.  
  
*JpegFileBufferSizeBytes*  
Type: UINT32  
  
\[in\] The size of the JPEG file buffer, in bytes.  
  
*pDesc*  
Type: [XG_VALIDATED_JPEG_DESC](../structs/xg_validated_jpeg_desc.md)\*
  
\[out\] The description of the validated JPEG file, as a pointer to an [XG_VALIDATED_JPEG_DESC](../structs/xg_validated_jpeg_desc.md) structure.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns `S_OK` if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This function validates a JPEG file for hardware decoding. The JPEG file is passed as a memory buffer, and the results are passed in the output description. This function only examines the JFIF header data; it does not decode the image on the CPU, and it does not inspect any of the image data in any way. If this function returns an error code, the DMA engine's JPEG decoder will not be able to successfully decode the JPEG file.  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG_VALIDATED_JPEG_DESC](../structs/xg_validated_jpeg_desc.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

