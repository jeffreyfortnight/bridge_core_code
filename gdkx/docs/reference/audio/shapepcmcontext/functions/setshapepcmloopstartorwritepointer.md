---
author: M-Stahl
title: "SetShapePcmLoopStartOrWritePointer"
description: "Sets the loop start for linear buffers or a write pointer for circular buffers."
kindex: SetShapePcmLoopStartOrWritePointer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapePcmLoopStartOrWritePointer  

Sets the loop start for linear buffers or a write pointer for circular buffers.  

## Syntax  
  
```cpp
HRESULT SetShapePcmLoopStartOrWritePointer(  
         SHAPE_PCM_CONTEXT* context,  
         UINT32 loopStartOrWritePointerInSamples  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_PCM_CONTEXT*](../structs/shape_pcm_context.md)  

  
Pointer to a [SHAPE_PCM_CONTEXT](../structs/shape_pcm_context.md) structure.  


*loopStartOrWritePointerInSamples* &nbsp;&nbsp;  
Type: UINT32  

  
Specifies the loop start or a write pointer.  


  
### Return value
Type: HRESULT
  
HRESULT success or error code.   
  
## Remarks

| Function | Description |  
| --- | --- |  
| Non-looping linear PCM | Start the voice using the ``SHAPE_SRC_COMMAND_TYPE_START`` constant for the Sample Rate Convertor (SRC). Let the voice play to the end, or optionally stop it short of the end using the ``SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE`` constant. For more information, see the [SHAPE_SRC_COMMAND_TYPE](../../shapesrccontext/enums/shape_src_command_type.md) enumeration.|  
| Infinite looping linear PCM | Set the Pulse Code Modulation (PCM) context loop count *loopCount* to the ``SHAPE_PCM_INFINITE_LOOP_COUNT`` constant. Start the voice using ``SHAPE_SRC_COMMAND_TYPE_START`` for the SRC. Let the voice play until you want to stop, either at the end of a loop using ``SHAPE_SRC_COMMAND_TYPE_STOP_END`` and let the voice play out, or immediately by using ``SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE``. |  
| Finite looping linear PCM | Set the PCM context loop count *loopCount* to [0, 254]. Start the voice using ``SHAPE_SRC_COMMAND_TYPE_START`` for the SRC. Let the voice play to the end, or optionally stop it at the end of a loop using ``SHAPE_SRC_COMMAND_TYPE_STOP_END`` and let the voice play out, or stop it immediately by using ``SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE``. |  
| Circular PCM | Start the voice using ``SHAPE_SRC_COMMAND_TYPE_START`` for the SRC. Keep streaming data, updating the PCM context write pointer, until you want to stop. Use ``SHAPE_SRC_COMMAND_TYPE_STOP_END`` to let the SRC play to the current PCM write pointer ``loopStartWritePointer``, or ``SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE``to stop it immediately. |  
  
## Requirements  
  
**Header:** shapepcmcontext.h

  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  

[Overview of ACP](../features\console\audio\overviews/acp-overview.md)  
[Overview of Shape](../features\console\audio\overviews/shape-overview.md)  
[shapepcmcontext](../reference\audio\shapepcmcontext/shapepcmcontext_members.md)
  
  



