---
author: sdgmiller
title: "DispatchX (Xbox One family)"
description: "Executes a command list from a thread group."
kindex:
- ID3D12GraphicsCommandList::DispatchX
- DispatchX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DispatchX (Xbox One family)  

Executes a command list from a thread group.

## Syntax  
  
```cpp
void DispatchX(  
         UINT ThreadGroupCountX,  
         UINT ThreadGroupCountY,  
         UINT ThreadGroupCountZ,  
         D3D12XBOX_DISPATCH_FLAGS Flags  
)  
```  
  
### Parameters  
  
*ThreadGroupCountX* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of groups dispatched in the x-dimension. Must be less than or equal to D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION (65535).  

*ThreadGroupCountY* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of groups dispatched in the y-dimension. Must be less than or equal to D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION (65535).  

*ThreadGroupCountZ* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of groups dispatched in the z-dimension. Must be less than or equal to D3D12_CS_DISPATCH_MAX_THREAD_GROUPS_PER_DIMENSION (65535). In feature level 10, the value for ThreadGroupCountZ must be 1.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DISPATCH_FLAGS](../../../enums/d3d12xbox_dispatch_flags.md)  
  
Flags for controlling this operation, as a bitwise-OR'd combination of **D3D12XBOX_DISPATCH_FLAGS** enumeration constants.  
  
### Return value

Type: void
  
## Remarks  
  
Use this method to specify the dispatch initiator parameters directly. If the shader is using Ordered Append, you must set **D3D12XBOX_DISPATCH_FLAG_ENABLE_ORDERED_APPEND** on the dispatch to avoid causing the GPU to hang.  

You call this method to execute commands in a [compute shader](https://learn.microsoft.com/windows/desktop/direct3d11/direct3d-11-advanced-stages-compute-shader). Within a thread group, a compute shader can be run on many threads in parallel. To index a particular thread within a thread group, use a 3D vector specified as (x,y,z).  

For the following illustration, assume that the thread group has 50 threads and the group's size is (5,5,2). A single thread is identified from a thread group with 50 threads in it, using the vector (4,1,1).  

Figure 1. Illustration of a single thread within a thread group of 50 threads  

![Diagram of a vector for a single thread in a thread group.](d3d11_thread_group_1.png)

The following illustration shows the relationship between the parameters passed to Dispatch (or DispatchX), Dispatch(5,3,2), the values specified in the *numthreads* attribute, numthreads(10,8,3), and the values that are passed to the compute shader for the thread-related system values: SV_GroupIndex, SV_DispatchThreadID, SV_GroupThreadID, and SV_GroupID.  

Figure 2.  The relationship between Dispatch (or DispatchX), thread groups, and threads  

![Diagram that shows the relationships between the parameters provided to Dispatch and DispatchX methods for thread group counts and the individual thread groups, and the relationship between a thread group and its individual threads, to illustrate how the various thread-related system values passed to the compute shader are identified.](threadgroupids.png)

This is the Xbox specific version of Dispatch method. For additional information about the generic Direct3d 12 version of the method, see [Dispatch](https://learn.microsoft.com/
windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-dispatch).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  

