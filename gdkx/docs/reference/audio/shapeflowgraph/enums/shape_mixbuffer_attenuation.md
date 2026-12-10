---
author: M-Stahl
title: "SHAPE_MIXBUFFER_ATTENUATION"
description: "Attenuation applied to a mix buffer (for allocation)."
kindex: SHAPE_MIXBUFFER_ATTENUATION
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_MIXBUFFER_ATTENUATION  

Attenuation applied to a mix buffer for allocation.  

## Syntax  
  
```cpp
enum SHAPE_MIXBUFFER_ATTENUATION    
{  
    SHAPE_MIXBUFFER_ATTENUATION_0_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_6_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_12_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_18_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_24_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_30_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_36_DB,  
    SHAPE_MIXBUFFER_ATTENUATION_42_DB  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_MIXBUFFER_ATTENUATION_0_DB | No attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_6_DB | 6 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_12_DB | 12 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_18_DB | 18 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_24_DB | 24 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_30_DB | 30 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_36_DB | 36 dB attenuation. |  
| SHAPE_MIXBUFFER_ATTENUATION_42_DB | 42 dB attenuation. |  
  
## Remarks

This enumeration is used by the functions ``SetCommand``,``GetAttenuationText``, ``SetProperty``, and ``ConvertAttenuation``. For more information about the flowgraphs used to direct the audio control processor, see [ACP Overview](../features\console\audio\overviews/acp-overview.md). For more information about the capabilities of the scalable hardware audio processing engine, see [SHAPE Overview](../features\console\audio\overviews/shape-overview.md).  

## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[XAudio2](../features\console\audio\overviews/xaudio2-overview.md)

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



