---
author: sdgmiller
title: "SetHangCallbacksX (Xbox One family)"
description: "Sets the callback functions to be invoked when the GPU hangs."
kindex:
- ID3D12Device::SetHangCallbacksX
- SetHangCallbacksX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetHangCallbacksX (Xbox One family)  

Sets the callback functions to be invoked when the GPU hangs.  

## Syntax  

```cpp
void SetHangCallbacksX(  
         D3D12XBOX_HANGBEGINCALLBACK pBeginCallback,  
         D3D12XBOX_HANGPRINTCALLBACK pPrintCallback,  
         D3D12XBOX_HANGDUMPCALLBACK pDumpCallback  
)  
```  

### Parameters  

*pBeginCallback* &nbsp;&nbsp;\_In\_  
Type: D3D12XBOX_HANGBEGINCALLBACK  

Pointer to the callback function to invoke at the beginning of the hang dump. Return value from the callback determines if the hang dump is written out; 1 indicates that a dump file should be written out and 0 indicates that a dump file shouldn't be written out.

*pPrintCallback* &nbsp;&nbsp;\_In\_  
Type: D3D12XBOX_HANGPRINTCALLBACK  

Pointer to the callback function to invoke for every line printed as part of the hang dump.

*pDumpCallback* &nbsp;&nbsp;\_In\_  
Type: D3D12XBOX_HANGDUMPCALLBACK  

Pointer to the callback function to invoke at the end of the hang dump.  

### Return value  
Type: void

### Remarks
These callbacks can be used to insert title specific information or to dump output during the QA process.

## Requirements  

**Header:** d3d12_x.h

**Library:**  d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


