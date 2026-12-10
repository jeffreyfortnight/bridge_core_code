---
author: sdgmiller
title: "D3D12_INDIRECT_ARGUMENT_TYPE (Xbox Series consoles)"
description: "Argument types for indirect parameters, used for the D3D12_INDIRECT_ARGUMENT_DESC structure."
kindex: D3D12_INDIRECT_ARGUMENT_TYPE
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_INDIRECT_ARGUMENT_TYPE (Xbox Series consoles)  

Argument types for indirect parameters, used for the <a href="https://msdn.microsoft.com/library/windows/desktop/dn986733(v=vs.85).aspx">D3D12_INDIRECT_ARGUMENT_DESC</a> structure.  

## Syntax  
  
```cpp
typedef enum D3D12_INDIRECT_ARGUMENT_TYPE
{  
    D3D12_INDIRECT_ARGUMENT_TYPE_DRAW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED,  
    D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH,  
    D3D12_INDIRECT_ARGUMENT_TYPE_VERTEX_BUFFER_VIEW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_INDEX_BUFFER_VIEW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT,  
    D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT_BUFFER_VIEW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_SHADER_RESOURCE_VIEW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_UNORDERED_ACCESS_VIEW,  
    D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH_RAYS,
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PADDING = 100,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PRIMITIVE_TOPOLOGY,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DESCRIPTOR_TABLE,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PIPELINE_STATE,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCHX,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_L2,  
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_SINGLE = D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_L2,
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DPBB_BREAK_BATCH,
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH_X,
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_FLUSH_PIPELINEX,
    D3D12XBOX_INDIRECT_ARGUMENT_TYPE_COMPUTE_SHADER_LAUNCH_PARAMETERSX,
} D3D12_INDIRECT_ARGUMENT_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_INDIRECT_ARGUMENT_TYPE_DRAW | Indicates that the type is a Draw call. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED | Indicates that the type is a DrawIndexed call. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH | Indicates that the type is a Dispatch call. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_VERTEX_BUFFER_VIEW | Indicates that the type is a vertex buffer view. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_INDEX_BUFFER_VIEW | Indicates that the type is an index buffer view. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT | Indicates that the type is a constant. |  
| D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT_BUFFER_VIEW | Indicates that the type is a constant buffer view (CBV). |  
| D3D12_INDIRECT_ARGUMENT_TYPE_SHADER_RESOURCE_VIEW | Indicates that the type is a shader resource view (SRV). |  
| D3D12_INDIRECT_ARGUMENT_TYPE_UNORDERED_ACCESS_VIEW | Indicates that the type is an unordered access view (UAV). |  
| D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH_RAYS | Indicates that the type is a DispatchRays call. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PADDING | Used to skip data in the argument buffer. The *Padding.SizeInBytes* argument dictates the amount of padding to skip, in bytes; it must be a multiple of 4 and can't be greater than 64. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PRIMITIVE_TOPOLOGY | Primitive topology. Used to set the primitive topology. The topology appears in the argument buffer as a single 32-bit dword of type **D3D12_PRIMITIVE_TOPOLOGY**. The topology must match that of the currently set graphics pipeline state. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DESCRIPTOR_TABLE | Used to set a descriptor table. The *DescriptorTable.RootParameterIndex* member dictates the index of the root parameter to be set. The descriptor table appears in the argument buffer as a 64-bit **D3D12_GPU_DESCRIPTOR_HANDLE** value. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PIPELINE_STATE | Used to set a graphics-pipeline state object or compute-pipeline state object. The pipeline state object appears in the argument buffer as a 24-byte **D3D12XBOX_DESCRIPTOR_PIPELINE_STATE** descriptor that represents the pipeline state.  You can query the **D3D12XBOX_DESCRIPTOR_PIPELINE_STATE** descriptor from an *ID3D12PipelineState* object by calling [GetDescriptorX](../../d3d12_x/interfaces/id3d12pipelinestate/methods/id3d12pipelinestate_getdescriptorx.md). The microcode fully optimizes all switching of graphics pipeline state in the argument buffer. For example, if the same graphics-pipeline state object is set consecutively, the microcode early-outs without setting any registers; if two graphics-pipeline state objects are set consecutively and use different shaders, but if all context register values (such as those for blend state) are the same, then the microcode forgoes setting any context registers and thereby avoids a context roll. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCHX | Indicates that the type is a [DispatchX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_dispatchx.md) call. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_L2 | This type is the same as **D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH** but includes an additional (direct) parameter of type **D3D12XBOX_DISPATCH_FLAGS**. This member is an Xbox One extension. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_SINGLE | Indicates that the type is a Dispatch call and there is only 1 argument in the Command Signature. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DPBB_BREAK_BATCH | Indicates that the type is a Deferred Primitive Batch Binning (DPBB) break batch event. Required if the title is manually controlling break batches and is switching PSO during the Execute Indirect |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH_X | Indicates that the type is a DispatchMeshX call. |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_FLUSH_PIPELINEX |  Indicates that the type is a Flush PipelineX call (similar functionality to [FlushPipelineX](../../d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_flushpipelinex.md)) |  
| D3D12XBOX_INDIRECT_ARGUMENT_TYPE_COMPUTE_SHADER_LAUNCH_PARAMETERSX | Indicates that the type is overriding compute shader launch parameters. See [SetComputeShaderLaunchParametersX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_setcomputeshaderlaunchparametersx.md) and [D3D12XBOX_COMPUTE_SHADER_LAUNCH_PARAMETERS](../structs/d3d12xbox_compute_shader_launch_params.md).  |  

## Remarks  
  
This enumeration is used by the [D3D12_INDIRECT_ARGUMENT_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_indirect_argument_desc) structure.

The Microsoft Game Development Kit (GDK) for Xbox One defines the extension members in this enumeration, starting with **D3D12XBOX_INDIRECT_ARGUMENT_TYPE_PADDING**. For the non-Xbox&ndash;specific version of this enumeration, see [D3D12_INDIRECT_ARGUMENT_TYPE](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_indirect_argument_type).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles    
## See also

[d3d12_x](../../d3d12_x/d3d12_x_members.md)
  
