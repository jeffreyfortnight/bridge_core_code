---
author: M-Stahl
title: "GetXmaBlockContainingSample"
description: "Use a specified seek table to find the XMA block that contains a specified decoded sample."
kindex: GetXmaBlockContainingSample
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetXmaBlockContainingSample  

Uses a specified seek table to find the Xbox Media Audio (XMA) block that contains a specified decoded sample. The seek table entries in an XMA file are stored in big-endian form and sometimes need to be converted before this function is called.

## Syntax  
  
```cpp
HRESULT GetXmaBlockContainingSample(  
         DWORD nBlockCount,  
         const DWORD* pSeekTable,  
         DWORD nDesiredSample,  
         DWORD* pnBlockContainingSample,  
         DWORD* pnSampleOffsetWithinBlock  
)  
```  
  
### Parameters  
  
*nBlockCount* &nbsp;&nbsp;  
Type: DWORD  

Number of blocks in the file. Same as the number of entries in the seek table.

*pSeekTable* &nbsp;&nbsp;\_In\_count\_(nBlockCount)  
Type: DWORD*  

Pointer to the seek table data.  

*nDesiredSample* &nbsp;&nbsp;  
Type: DWORD  

  
Decoded sample to locate.  


*pnBlockContainingSample* &nbsp;&nbsp;\_Out\_  
Type: DWORD*  

  
Index of the block that contains the sample.  


*pnSampleOffsetWithinBlock* &nbsp;&nbsp;\_Out\_  
Type: DWORD*  

  
Position of the sample in this block.  


  
### Return value

Type: HRESULT
  
Success ``S_OK`` or error ``E_FAIL`` code.  
  
## Remarks  
  
This function uses the ``pSeekTable`` pointer to find the XMA block that contains a given decoded sample. The seek table entries in an XMA file are stored in big-endian form.  

> [!NOTE]
> The seek table entries may need to be converted prior to calling this function. 

For more information about XMA2, see [Overview of XMA2](../features\console\audio\overviews/xma2-overview.md). For an overview of the audio architecture of Xbox One, see **The sound of the future**: [The audio architecture in Xbox One](../features\console\audio\overviews/xbox-one-audio-architecture.md).  
  
## Requirements  
  
**Header:** xma2defs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xma2defs](../reference\audio\xma2defs/xma2defs_members.md)
  
  



