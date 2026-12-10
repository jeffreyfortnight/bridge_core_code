---
author: sdgmiller
title: "EnqueueDwordsX (Xbox One family)"
description: "Copies an array of SDMA command packet DWORD values into the command list. This method is for developer experimentation and is not functional on retail builds of Direct3D 12."
kindex:
- ID3D12XboxDmaCommandList::EnqueueDwordsX
- EnqueueDwordsX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::EnqueueDwordsX (Xbox One family)  

Copies an array of System DMA (Direct Memory Access) command packet DWORD values into the command list. This method is for developer experimentation and is not functional on retail builds of Direct3D 12.  

## Syntax  
  
```cpp
void EnqueueDwordsX(  
         const UINT32* pPacketDwords,  
         UINT32 DwordCount  
)  
```  
  
### Parameters  
  
*pPacketDwords* &nbsp;&nbsp;\_In\_reads\_bytes\_(DwordCount*4)  
Type: UINT32*  
  
A pointer to an array of DWORDs.  

*DwordCount* &nbsp;&nbsp;  
Type: UINT32  
  
The number of DWORDs in the array specified by *pPacketDwords*.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)

