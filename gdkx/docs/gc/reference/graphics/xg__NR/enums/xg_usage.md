---
author: sdgmiller
title: "XG_USAGE (Xbox One family)"
description: "Identifies the expected usage of resources during rendering. The usage directly reflects whether a resource is accessible by the CPU and/or GPU."
ms.assetid: T:Windows.Xbox.NativeReference.XG_USAGE
kindex: XG_USAGE
ms.author: mattlee
ms.topic: reference
edited: 07/02/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_USAGE (Xbox One family)  
  
Identifies the expected usage of resources during rendering. The usage directly reflects whether a resource is accessible by the CPU and/or GPU (graphics processing unit).  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_USAGE
{
    XG_USAGE_DEFAULT = 0,
    XG_USAGE_IMMUTABLE = 1,
    XG_USAGE_DYNAMIC = 2,
    XG_USAGE_STAGING = 3
}  
```
  
<a id="ID4EDC"></a>
  
## Constants  
  
| Constant| Description| 
| --- | --- | 
| XG_USAGE_DEFAULT| A resource that requires read and write access by the GPU. This is likely to be the most common choice of usage. | 
| XG_USAGE_IMMUTABLE| A resource that can be read only by the GPU. It can't be written by the GPU and can't be accessed at all by the CPU. Because this type of a resource can't be changed after being created, it must be initialized when created. | 
| XG_USAGE_DYNAMIC| A resource accessible by both the GPU (read only) and CPU (write only). A dynamic resource is a good choice for a resource that will be updated by the CPU at least once per frame. To update a dynamic resource, use a <b>Map</b> method. XG_USAGE_DYNAMIC is not supported for offline and placement resources. If you try to use this enumeration constant for offline and placement resources, the create texture computer functions (such as [XGCreateTexture1DComputer](../functions/xgcreatetexture1dcomputer.md)) or the compute texture layout functions (such as [XGComputeTexture1DLayout](../functions/xgcomputetexture1dlayout.md)) will return E_INVALIDARGS. | 
| XG_USAGE_STAGING| A resource that supports GPU-to-CPU data transfers (copy). | 
  
<a id="remarks"></a>
  
## Remarks  
  
An app identifies how a resource is intended to be used (its usage) in a resource description. There are several structures for creating resources, including [XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md), [XG_TEXTURE2D_DESC](../structs/xg_texture2d_desc.md), [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md), and [XG_BUFFER_DESC](../structs/xg_buffer_desc.md).  
  
An app does not specify the type of memory (the pool) in which a  resource is to be created. Instead, you specify the intended usage of the resource and let the runtime (in concert with the driver and a memory manager) choose the type of memory that will achieve the best performance.  
  
<a id="Restrictions"></a>
  
### Resource usage restrictions  
  
Each usage dictates a trade-off between accessibility for the CPU and/or GPU. In general, higher-performance access for one of these two processors means lower-performance access for the other. At either extreme are the usages of **XG_USAGE_DEFAULT** and **XG_USAGE_STAGING**. **XG_USAGE_DEFAULT** restricts access almost entirely to the GPU. **XG_USAGE_STAGING** restricts access almost entirely to the CPU and allows only a data transfer (copy) of a resource between the GPU and CPU.  


   
  
**XG_USAGE_DYNAMIC** usage is a special case that optimizes the CPU-to-GPU flow of data when the CPU generates that data on the fly and sends it with high frequency. **XG_USAGE_DYNAMIC** is typically used on resources with vertex data and on constant buffers.  
  
   
  
**XG_USAGE_IMMUTABLE** usage is another special case that causes the GPU to generate data just once, when you create a resource. **XG_USAGE_IMMUTABLE** is well-suited to data like textures, because such data is typically read into memory from some file format. Therefore, when you create a texture with **XG_USAGE_IMMUTABLE**, the GPU reads that texture directly into memory.  
  
Use the following table to choose the usage that best describes how the resource is to be accessed by the CPU and GPU. There are performance trade-offs.  
  
| Resource usage| Default| Dynamic| Immutable| Staging| 
| --- | --- | --- | --- | --- | 
| GPU-Read| yes| yes| yes| yes<sup>1</sup>| 
| GPU-Write| yes| | | yes<sup>1</sup>| 
| CPU-Read| | | | yes<sup>1</sup>| 
| CPU-Write| | yes| | yes<sup>1</sup>| 
  
1: The GPU reads and writes of a resource with the **XG_USAGE_STAGING** usage are restricted to copy operations.   Also, because depth-stencil formats and multisample layouts are implementation details of a particular GPU design, in general, the operating system can't expose these formats and layouts to the CPU. Therefore, staging resources can't be depth-stencil buffers or multisampled render targets.  
  

  
Because **XG_USAGE_DYNAMIC** resources consume specific hardware capabilities, use them sparingly. The display driver typically allocates memory for **XG_USAGE_DYNAMIC** resources with a caching algorithm that favors CPU writes and hinders CPU reads.  Therefore, don't expect high performance or even consistent CPU reads from **XG_USAGE_DYNAMIC** resources.  

  
<a id="Bind"></a>
  
### Options for binding of resources   
  
To maximize performance, not all resource usage options can be used as input or output resources for the pipeline. This table identifies these limitations.  
  
| Resource can be bound as| Default| Dynamic| Immutable| Staging| 
| --- | --- | --- | --- | --- | 
| Input to a stage| yes<sup>2</sup>| yes<sup>3</sup>| yes|  | 
| Output from a stage| yes<sup>2</sup>|  |  |  | 
  
  * 2: If bound as an input and an output by using different views, each view must use different subresources.  
  * 3: The resource can be created only with a single subresource, can't be a texture array, and can't be a mipmap chain.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

