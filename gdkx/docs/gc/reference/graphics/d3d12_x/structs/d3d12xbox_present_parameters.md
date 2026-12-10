---
author: sdgmiller
title: "D3D12XBOX_PRESENT_PARAMETERS (Xbox One family)"
description: "Configures the presentation to be performed by ID3D12CommandQueue::PresentX."
kindex: D3D12XBOX_PRESENT_PARAMETERS
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_PARAMETERS (Xbox One family)  

Configures the presentation to be performed by [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md).  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PRESENT_PARAMETERS
{
    FLOAT ImmediateThresholdPercent;
    UINT ViewCount;
    UINT ExtendedDescCount;
    D3D12XBOX_PRESENT_DESC* pExtendedDescs;
    D3D12XBOX_PRESENT_FLAGS Flags;
} D3D12XBOX_PRESENT_PARAMETERS;
```
  
### Members  
  
*ImmediateThresholdPercent*
Type: FLOAT  
  
Percentage value that's between [0.0 and 100.0]. The value is used to control the amount of time that can elapse between a target VBlank and the subsequent VBlank before the target is considered as missed if it has not been presented yet. Missed targets outside the defined threshold will cause presentation to be deferred until the subsequent ImmediateThresholdPercent; on the other hand, missed targets within the threshold will be presented immediately, at the risk of the observed frame "tearing". A value of 0.0 defines that a presentation is always missed.

*ViewCount*
Type: UINT  
  
Number of player views in the presented frames. A value greater than 1 typically indicates the employment of split-screen multiplayer presentation where individual player regions within each plane are identified through a list of pSrcViewRects in the plane parameters. A value of 0 is permitted as a default and interpreted as indicating a single view when one or more planes have been presented, or as zero views when no planes are provided (that is, as a null presentation).

*ExtendedDescCount*
Type: UINT  
  
Number of extended descriptions provided in the *pExtendedDescs* list.

*pExtendedDescs*   
Type: [D3D12XBOX_PRESENT_DESC](../enums/d3d12xbox_present_desc_type.md)*  
 
Optional pointer to the first element in an array of extended descriptions. Allows for further customization of the presentation.

*Flags* &nbsp;&nbsp;   
Type: [D3D12XBOX_PRESENT_FLAGS](../enums/d3d12xbox_present_flags.md)  

Flags that provide additional control over the presentation.


## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md)
  
  

