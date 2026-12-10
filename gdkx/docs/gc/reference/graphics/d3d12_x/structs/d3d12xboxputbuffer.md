---
author: sdgmiller
title: "D3D12XboxPutBuffer (Xbox One family)"
description: "Structure for managing the writing of GPU commands to the current command buffer segment."
kindex: D3D12XboxPutBuffer
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxPutBuffer (Xbox One family)  

Structure for managing the writing of GPU commands to the current command buffer segment.  

## Syntax  
  
```cpp
typedef struct D3D12XboxPutBuffer {  
    const UINT32 BiasDwordCount;  
    const UINT32 MakeSpaceDwordCount;  
    UINT32 m_Reserved1[8];  
    D3D12XBOX_PPUT m_pCurrent;  
    D3D12XBOX_PPUT m_pLimit;  
    D3D12XBOX_PPUT m_pLimit_Draw;  
    D3D12XBOX_PPUT m_pLimit_Api;  
    D3D12XBOX_PPUT m_pUnbiasedLimit_Api;  
    UINT32 m_Reserved2[64];  
} D3D12XboxPutBuffer  
```
  
### Members  
  
*BiasDwordCount*  
Type: const UINT32  
  
Number of dwords by which m_pPutLimit is biased downward from the true limit.  
  
*MakeSpaceDwordCount*  
Type: const UINT32  
  
Minimum number of dwords available after MakeSpace is called.  
  
*m_Reserved1*  
Type: UINT32[8]  
  
Reserved space.  
  
*m_pCurrent*  
Type: D3D12XBOX_PPUT  
  
Points to the location in the segment currently being constructed where the next GPU command will be added.  
  
*m_pLimit*  
Type: D3D12XBOX_PPUT  
  
Points to the end of the current segment biased down by BiasDwordCount dwords. If m_pCurrent < m_pLimit, then it's guaranteed that there are at least 66 dwords of room left in the ring buffer. If m_pCurrent >= m_pLimit, then MakeSpace() must be called before any more data can be added.  
  
*m_pLimit_Draw*  
Type: D3D12XBOX_PPUT  
  
Same as m_pLimit but usually null on INSTRUMENTED builds. This allows D3D to add out-of-line timing instrumentation to Draw calls while keeping all other API calls inlined.  
  
*m_pLimit_Api*  
Type: D3D12XBOX_PPUT  
  
Same as m_pLimit but always null on DEBUG builds. Because checking parameters inline would be impractical, this is used by inline API implementations to allow D3D to pull the calls out of line and thereby perform a full check of parameters.  
  
*m_pUnbiasedLimit_Api*  
Type: D3D12XBOX_PPUT  
  
Same as m_pLimit_Api but not biased down by BiasDwordCount. This is used by API calls when the size of the packet might exceed BiasDwordCount dwords.  
  
*m_Reserved2*  
Type: UINT32[64]  
  
Reserved space.  
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

