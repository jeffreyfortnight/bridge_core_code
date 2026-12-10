---
author: M-Stahl
title: "GetXmaPacketSkipCount"
description: "Helper function for the XMA2PACKET structure. Returns the packets from other streams to skip."
kindex: GetXmaPacketSkipCount
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaPacketSkipCount  

A helper function for the ``XMA2PACKET`` structure. It returns the packets from other streams to be skipped.  

## Syntax  
  
```cpp
DWORD GetXmaPacketSkipCount(  
         const BYTE* pPacket  
)  
```  
  
### Parameters  
  
*pPacket* &nbsp;&nbsp;\_In\_bytecount\_(4)  
Type: BYTE*  

  
Pointer to the packet.  

### Return value

Type: DWORD
  
The skip count.  
  
## Remarks  
  
``GetXmaPacketSkipCount`` is an inline helper function for the ``XMA2PACKET`` structure. It returns the packets from other streams to be skipped. 

> [!NOTE]
> Bitfields cannot be read directly on little-endian architectures such as the Intel x86 because they are laid out in big-endian form. 

For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).  
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



