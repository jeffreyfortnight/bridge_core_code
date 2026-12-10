---
author: M-Stahl
title: "SetShapeAllocMixBufferCommand"
description: "Allocates a virtual mix buffer."
kindex: SetShapeAllocMixBufferCommand
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeAllocMixBufferCommand  

Allocates a virtual mix buffer.  

## Syntax  
  
```cpp
HRESULT SetShapeAllocMixBufferCommand(  
         SHAPE_FLOWGRAPH_COMMAND* command,  
         UINT32 virtualId,  
         UINT32 numIn,  
         UINT32 numOut,  
         SHAPE_MIXBUFFER_ATTENUATION attenuation  
)  
```  
  
### Parameters  
  
*command* &nbsp;&nbsp;\_Inout\_  
Type: SHAPE_FLOWGRAPH_COMMAND* 

  
The [SHAPE_FLOWGRAPH_COMMAND](../structs/shape_flowgraph_command.md) command to initialize.  


*virtualId* &nbsp;&nbsp;  
Type: UINT32  

  
Virtual ID of the mix buffer, from 0 to 8191, inclusive. Each allocated mix buffers must have a unique virtual ID.  


*numIn* &nbsp;&nbsp;  
Type: UINT32  

  
Number of inputs to the mix buffer. This value specifies the number of Scalable Hardware Audio Processing Engine (SHAPE) blocks that will output to this mix buffer.   


*numOut* &nbsp;&nbsp;  
Type: UINT32  

  
Number of outputs from the mix buffer. This value specifies the number of SHAPE blocks that will read from this mix buffer.   


*attenuation* &nbsp;&nbsp;  
Type: SHAPE_MIXBUFFER_ATTENUATION

  
One member of the [SHAPE_MIXBUFFER_ATTENUATION](../enums/shape_mixbuffer_attenuation.md) enumeration. This value specifies the dB attenuation applied to all inputs to this mix buffer.  

  
### Return value

Type: HRESULT
  
If the function succeeds, it returns ``S_OK``. If one or more arguments are invalid, the function returns ``E_INVALIDARG``.  
  
## Remarks  
  
All mix buffers are single channel (mono) and must be allocated before use. Although there are a total of 128 physical mix buffers, there are 8192 virtual mix buffers available. Physical mix buffers can be reused, but virtual mix buffers cannot be.

The execution list uses virtual IDs for mix buffer assignments. It is only when an allocate command is executed that a physical mix buffer is bound to a given virtual ID. Subsequent commands that use a given virtual ID will be directed to the allocated physical mix buffer. The allocate command is dispatched from the SHAPE Processor to the mix buffer block, which performs the virtual ID to physical mix buffer binding.

Many titles do not implement flowgraphs directly. [XAudio2](../features\console\audio\overviews/xma2-overview.md) and audio middleware implement SHAPE components implicitly. However, constructing flowgraphs provides the greatest flexibility and access to the audio-acceleration capabilities of the Xbox One console.


  
## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[ACP Overview](../features\console\audio\overviews/acp-overview.md)

[SHAPE Overview](../features\console\audio\overviews/shape-overview.md)

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



