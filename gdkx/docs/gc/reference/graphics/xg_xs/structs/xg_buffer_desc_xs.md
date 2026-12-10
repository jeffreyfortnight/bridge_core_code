---
author: sdgmiller
title: "XG_BUFFER_DESC (Xbox Series consoles)"
description: "Describes a buffer resource, using a Direct3D 11-style structure."
kindex: XG_BUFFER_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_BUFFER_DESC (Xbox Series consoles)  

Describes a buffer resource, using a Direct3D 11-style structure.

## Syntax  
  
```cpp
typedef struct XG_BUFFER_DESC {  
    UINT ByteWidth;  
    XG_USAGE Usage;  
    UINT BindFlags;  
    UINT CPUAccessFlags;  
    UINT MiscFlags;  
    UINT StructureByteStride;  
} XG_BUFFER_DESC  
```
  
### Members  
  
*ByteWidth*  
Type: UINT  
  
The size of the buffer, in bytes.  
  
*Usage*  
Type: [XG_USAGE](../../xg__NR/enums/xg_usage.md)  
  
Specifies expected resource usage during rendering.  
  
*BindFlags*  
Type: UINT  
  
[XG_BIND_FLAG](../../xg__NR/enums/xg_bind_flag.md) enumeration constants, combined with a bitwise OR operation, that specify how the buffer is to be bound to the pipeline.  
  
*CPUAccessFlags*  
Type: UINT  
  
[XG_CPU_ACCESS_FLAG](../../xg__NR/enums/xg_cpu_access_flag.md) enumeration constants, combined with a bitwise OR operation, that specify the types of CPU access allowed for the buffer. If CPU access isn't required, this value is set to 0.  
  
*MiscFlags*  
Type: UINT  
  
[XG_RESOURCE_MISC_FLAG](../../xg__NR/enums/xg_resource_misc_flag.md) enumeration constants, combined with a bitwise OR operation, that specify additional options for the buffer. If additional options aren't used, this value is set to 0.  
  
*StructureByteStride*  
Type: UINT  
  
For structured buffers, the size of each element in the buffer's structure, in bytes. If the buffer resource isn't a structured buffer, this value is set to 0.  
  
For structured buffers, the size value in **StructureByteStride** must match the size of the format of views used with the buffer. For example, if you use a shader resource view (SRV) to read a buffer in a pixel shader, then the SRV format's size must match the size value in **StructureByteStride**. For more information, see [Structured Buffer](https://msdn.microsoft.com/library/ff476335.aspx).  
  
## Remarks  
  
This structure is used by the [XGComputeBufferLayout](../../xg__NR/functions/xgcomputebufferlayout.md) function to compute the hardware alignment for a buffer resource.  
  
The binding flags in the `XG_BIND_FLAG` enumeration, except for `XG_BIND_CONSTANT_BUFFER`, can be combined in `BindFlags` using a logical OR operation. However, you should use a single binding flag at a time, to allow the device to optimize the resource usage.  
  
## Requirements  
  
**Header:** xg_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

