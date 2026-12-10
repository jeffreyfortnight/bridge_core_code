---
author: M-Stahl
title: "ACP_COMMAND_UPDATE_ALL_CONTEXTS"
description: "Command for updating arrays of all SHAPE context types."
kindex: ACP_COMMAND_UPDATE_ALL_CONTEXTS
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_COMMAND_UPDATE_ALL_CONTEXTS  

Command for updating arrays of all Scalable Hardware Audio Processing Engine (SHAPE) context types.   

## Syntax  
  
```cpp
typedef struct ACP_COMMAND_UPDATE_ALL_CONTEXTS {  
    UINT32 srcEntryCount;  
    UINT32 eqCompEntryCount;  
    UINT32 filtVolEntryCount;  
    UINT32 dmaReadEntryCount;  
    UINT32 dmaWriteEntryCount;  
    UINT32 pcmEntryCount;  
    UINT32 xmaEntryCount;  
    APU_ADDRESS srcEntries;  
    APU_ADDRESS eqCompEntries;  
    APU_ADDRESS filtVolEntries;  
    APU_ADDRESS dmaReadEntries;  
    APU_ADDRESS dmaWriteEntries;  
    APU_ADDRESS pcmEntries;  
    APU_ADDRESS xmaEntries;  
    UINT32 srcIndexCount;  
    UINT32 eqCompIndexCount;  
    UINT32 filtVolIndexCount;  
    UINT32 dmaReadIndexCount;  
    UINT32 dmaWriteIndexCount;  
    UINT32 pcmIndexCount;  
    UINT32 xmaIndexCount;  
    APU_ADDRESS srcIndices;  
    APU_ADDRESS eqCompIndices;  
    APU_ADDRESS filtVolIndices;  
    APU_ADDRESS dmaReadIndices;  
    APU_ADDRESS dmaWriteIndices;  
    APU_ADDRESS pcmIndices;  
    APU_ADDRESS xmaIndices;  
} ACP_COMMAND_UPDATE_ALL_CONTEXTS  
```
  
### Members  
  
*srcEntryCount*  
Type: UINT32  
  
Count of Sample Rate Convertor (SRC) entries.  
  
*eqCompEntryCount*  
Type: UINT32  
  
Count of EQ/Comp entries.  
  
*filtVolEntryCount*  
Type: UINT32  
  
Count of Filter/Volume entries.  
  
*dmaReadEntryCount*  
Type: UINT32  
  
Count of Direct Memory Access (DMA) entries that read from a mix buffer.  
  
*dmaWriteEntryCount*  
Type: UINT32  
  
Count of DMA entries that write to a mix buffer.  
  
*pcmEntryCount*  
Type: UINT32  
  
Count of pulse-code modulation (PCM) entries.  
  
*xmaEntryCount*  
Type: UINT32  
  
Count of Xbox Media Audio (XMA) entries.  
  
*srcEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of SRC entries.  
  
*eqCompEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of EQ/Comp entries.  
  
*filtVolEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of Filter/Volume entries.  
  
*dmaReadEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of DMA entries that read from a mix buffer.  
  
*dmaWriteEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of DMA entries that write to a mix buffer.  
  
*pcmEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of PCM entries.  
  
*xmaEntries*  
Type: APU_ADDRESS  
  
Pointer to an array of XMA entries.  
  
*srcIndexCount*  
Type: UINT32  
  
Count of SRC indices.  
  
*eqCompIndexCount*  
Type: UINT32  
  
Count of EQ/Comp indices.  
  
*filtVolIndexCount*  
Type: UINT32  
  
Count of Filter/Volume indices.  
  
*dmaReadIndexCount*  
Type: UINT32  
  
Count of DMA indices that read from a mix buffer.  
  
*dmaWriteIndexCount*  
Type: UINT32  
  
Count of DMA indices that write to a mix buffer.  
  
*pcmIndexCount*  
Type: UINT32  
  
Count of PCM indices.  
  
*xmaIndexCount*  
Type: UINT32  
  
Count of XMA indices.  
  
*srcIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into SRC entries.  
  
*eqCompIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into EQ/Comp entries.  
  
*filtVolIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into Filter/Volume entries.  
  
*dmaReadIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into DMA read entries.  
  
*dmaWriteIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into DMA write entries.  
  
*pcmIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into PCM entries.  
  
*xmaIndices*  
Type: APU_ADDRESS  
  
Array of unsigned 16-bit indices into XMA entries.  
  
## Remarks  
  
There are two methods of performing block updates.

In the direct method, the *\*EntryCount* and *\*Entries* members are used and the index members are ignored. The block update behaves as follows.  

```cpp
    for(i = 0; i < entryCount; ++i)
    {
        UpdateContext(entries[i]);
    } 
```

In the indirect method, the *\*IndexCount* and *\*Indices* members are used and the entry members are ignored. The block update behaves as follows.  

```cpp
    for(int i = 0; i < indexCount; ++i)
    {
        UpdateContext(entries[indices[i] ]);
    }  
```

To update a single context, use the [ACP_COMMAND_UPDATE_CONTEXTS](./acp_command_update_contexts.md) structure.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SubmitCommand](../interfaces/IAcpHal/methods/iacphal_submitcommand.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



