---
author: M-Stahl
title: "GetXmaFrameLengthInBits"
description: "Reads a specified frame's LengthInBits field."
kindex: GetXmaFrameLengthInBits
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaFrameLengthInBits  

Reads the ``LengthInBits`` field of a specified frame.  

## Syntax  
  
```cpp
DWORD GetXmaFrameLengthInBits(  
         const BYTE* pPacket,  
         DWORD nBitPosition  
)  
```  
  
### Parameters  
  
*pPacket* &nbsp;&nbsp;\_In\_  
Type: BYTE*  

  
Pointer to XMA packets that contain the frame.  


*nBitPosition* &nbsp;&nbsp;  
Type: DWORD  

  
Bit offset of the frame within this packet.  


  
### Return value

Type: DWORD
  
Length, in bits.  
  
## Remarks  
  
As shown in the code example below, this function reads the ``LengthInBits`` field of a specified frame.

```cpp

__inline DWORD GetXmaFrameLengthInBits
(
    __in_bcount(nBitPosition / 8 + 3)
    __in const BYTE* pPacket,  // Pointer to XMA packet[s] containing the frame
    DWORD nBitPosition         // Bit offset of the frame within this packet
)
{
    DWORD nRegion;
    DWORD nBytePosition = nBitPosition / 8;
    DWORD nBitOffset = nBitPosition % 8;

    if (nBitOffset < 2) // Only need to read 2 bytes (and might not be safe to read more)
    {
        nRegion = (DWORD)(pPacket[nBytePosition+0]) << 8 |
                  (DWORD)(pPacket[nBytePosition+1]);
        return (nRegion >> (1 - nBitOffset)) & 0x7FFF;  // Last 15 bits
    }
    else // Need to read 3 bytes
    {
        nRegion = (DWORD)(pPacket[nBytePosition+0]) << 16 |
                  (DWORD)(pPacket[nBytePosition+1]) << 8 |
                  (DWORD)(pPacket[nBytePosition+2]);
        return (nRegion >> (9 - nBitOffset)) & 0x7FFF;  // Last 15 bits
    }
}
```

For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).  
  
## Requirements  
  
**Header:** xma2defs.h

**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



