---
author: sdgmiller
title: "XG_BUFFER_DESC (Xbox One family)"
description: "Describes a buffer resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_BUFFER_DESC
kindex: XG_BUFFER_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_BUFFER_DESC (Xbox One family)  
  
Describes a buffer resource.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_BUFFER_DESC {  
    UINT ByteWidth;
    XG_USAGE Usage;
    UINT BindFlags;
    UINT CPUAccessFlags;
    UINT MiscFlags;
    UINT StructureByteStride;
    UINT ESRAMOffsetBytes;
    UINT ESRAMUsageBytes;
} XG_BUFFER_DESC  
```
  
<a id="membersSection"></a>
  
### Members
  
*ByteWidth*  
Type: UINT  
  
The size of the buffer, in bytes.  
  
*Usage*  
Type: [XG_USAGE](../enums/xg_usage.md)  
  
Specifies expected resource usage during rendering.  
  
*BindFlags*  
Type: UINT  
  
[XG_BIND_FLAG](../enums/xg_bind_flag.md) enumeration constants, combined with a bitwise OR operation, that specify how the buffer is to be bound to the pipeline.  
  
*CPUAccessFlags*  
Type: UINT  
  
[XG_CPU_ACCESS_FLAG](../enums/xg_cpu_access_flag.md) enumeration constants, combined with a bitwise OR operation, that specify the types of CPU access allowed for the buffer. If CPU access isn't required, this value is set to 0.  
  
*MiscFlags*  
Type: UINT  
  
[XG_RESOURCE_MISC_FLAG](../enums/xg_resource_misc_flag.md) enumeration constants, combined with a bitwise OR operation, that specify additional options for the buffer. If additional options aren't used, this value is set to 0.  
  
*StructureByteStride*  
Type: UINT  
  
For structured buffers, the size of each element in the buffer's structure, in bytes. If the buffer resource isn't a structured buffer, this value is set to 0.  
  
For structured buffers, the size value in **StructureByteStride** must match the size of the format of views used with the buffer. For example, if you use a shader resource view (SRV) to read a buffer in a pixel shader, then the SRV format's size must match the size value in **StructureByteStride**. For more information, see [Structured Buffer](https://msdn.microsoft.com/library/ff476335.aspx).  
  
*ESRAMOffsetBytes*  
Type: UINT  
  
The starting offset, in bytes, of Enhanced Static Random Access Memory (ESRAM) used by the buffer. ESRAM is 32 MB of dedicated RAM that can be directly accessed only by the GPU. You can request from 0 to 32 MB, in multiples of 4KB, of ESRAM for the buffer resource.    
  
*ESRAMUsageBytes*  
Type: UINT  
  
The amount, in bytes, of ESRAM used by the buffer. If this value is set to 0, then all remaining ESRAM beyond the starting offset specified in **ESRAMOffsetBytes** is used, up to 32 MB - **ESRAMOffsetBytes**. If this value is set to zero and the surface doesn't fit, the buffer uses 32 MB - **ESRAMOffsetBytes**, spilling the remainder.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by the [XGComputeBufferLayout](../functions/xgcomputebufferlayout.md) function to compute the hardware alignment for a buffer resource.  
  
The binding flags in the `XG_BIND_FLAG` enumeration, except for `XG_BIND_CONSTANT_BUFFER`, can be combined in `BindFlags` using a logical OR operation. However, you should use a single binding flag at a time, to allow the device to optimize the resource usage.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

