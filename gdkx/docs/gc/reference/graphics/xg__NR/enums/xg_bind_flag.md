---
author: sdgmiller
title: "XG_BIND_FLAG (Xbox One family)"
description: "Specifies how a resource is to be bound to the pipeline."
ms.assetid: T:Windows.Xbox.NativeReference.XG_BIND_FLAG
kindex: XG_BIND_FLAG enumeration
ms.author: mattlee
ms.topic: reference
edited: 07/03/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_BIND_FLAG (Xbox One family)  
  
Specifies how a resource is to be bound to the pipeline.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_BIND_FLAG
{
    XG_BIND_VERTEX_BUFFER = 0x1L,
    XG_BIND_INDEX_BUFFER = 0x2L,
    XG_BIND_CONSTANT_BUFFER = 0x4L,
    XG_BIND_SHADER_RESOURCE = 0x8L,
    XG_BIND_STREAM_OUTPUT = 0x10L,
    XG_BIND_RENDER_TARGET = 0x20L,
    XG_BIND_DEPTH_STENCIL = 0x40L,
    XG_BIND_UNORDERED_ACCESS = 0x80L,
    XG_BIND_DECODER = 0x200L,
    XG_BIND_VIDEO_ENCODER = 0x400L
}  
```
  
<a id="ID4EDE"></a>
  
## Constants  
  
| Constant | Description |
| -------- | ----------- |
| XG_BIND_VERTEX_BUFFER | Bind a buffer as a vertex buffer to the input-assembler stage. |
| XG_BIND_INDEX_BUFFER | Bind a buffer as an index buffer to the input-assembler stage. |
| XG_BIND_CONSTANT_BUFFER | Bind a buffer as a constant buffer to a shader stage; this flag may not be combined with any other binding flag. |
| XG_BIND_SHADER_RESOURCE | Bind a buffer or texture to a shader stage. |
| XG_BIND_STREAM_OUTPUT | Bind an output buffer for the stream-output stage. |
| XG_BIND_RENDER_TARGET | Bind a texture as a render target for the output-merger stage. |
| XG_BIND_DEPTH_STENCIL | Bind a texture as a depth-stencil target for the output-merger stage. |
| XG_BIND_UNORDERED_ACCESS | Bind an [unordered access](https://learn.microsoft.com/windows/desktop/direct3d12/resource-binding-flow-of-control) resource. |
| XG_BIND_DECODER | Set this flag to indicate that a [2D texture](https://msdn.microsoft.com/library/ff476906.aspx) is used to receive output from the decoder API. |
| XG_BIND_VIDEO_ENCODER | Set this flag to indicate that a [2D texture](https://msdn.microsoft.com/library/ff476906.aspx) is used to receive input from the video encoder API. |
  
<a id="remarks"></a>
  
## Remarks  
  
The binding flags in the **XG_BIND_FLAG** enumeration, except for **XG_BIND_CONSTANT_BUFFER**, can be combined using a logical OR operation. However, you should use a single binding flag at a time, to allow the device to optimize the resource usage.  
  
This enumeration is used by:  
  
  * [XG_BUFFER_DESC](../structs/xg_buffer_desc.md), when creating a buffer.   
  * [XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md), [XG_TEXTURE2D_DESC](../structs/xg_texture2d_desc.md), or [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md), when creating a texture.  
  
A shader-resource buffer is not a constant buffer; rather, it is a texture or buffer resource that is bound to a shader, that contains texture or buffer data (it is not limited to a single element type in the buffer). 
   
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
[XG_BUFFER_DESC](../structs/xg_buffer_desc.md)  
[XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md)  
[XG_TEXTURE2D_DESC](../structs/xg_texture2d_desc.md)  
[XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md)  

