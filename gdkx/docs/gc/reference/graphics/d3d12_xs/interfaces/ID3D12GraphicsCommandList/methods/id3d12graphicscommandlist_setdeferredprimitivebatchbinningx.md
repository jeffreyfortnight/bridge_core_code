---
author: sdgmiller
title: "SetDeferredPrimitiveBatchBinningX (Xbox Series consoles)"
description: "Sets the Deferred Primitive Batch Binning (DPBB) state."
kindex:
- ID3D12GraphicsCommandList::SetDeferredPrimitiveBatchBinningX
- DPBB, ID3D12GraphicsCommandList::SetDeferredPrimitiveBatchBinningX
- Deferred Primitive Batch Binning, ID3D12GraphicsCommandList::SetDeferredPrimitiveBatchBinningX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetDeferredPrimitiveBatchBinningX (Xbox Series consoles)  

Sets the Deferred Primitive Batch Binning (DPBB) state.

## Syntax  
  
```cpp
void SetDeferredPrimitiveBatchBinningX(  
         const D3D12XBOX_DPBB_STATE* pBinningState  
)  
```  
  
### Parameters  
  
*pBinningState* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_DPBB_STATE*](../../../structs/d3d12xbox_dpbb_state.md)  
  
A pointer to the DPBB state to set.    
  
  
### Return value  
Type: void
  
No return value.  
  
## Remarks  
  
DPBB state is reset to defaults on Command List reset. 

An example usage of the API:
```cpp
// Set DPBB State
D3D12XBOX_DPBB_STATE dpbb = {};
dpbb.Flags = D3D12XBOX_BINNING_FLAG_NONE;
dpbb.BinningMode = D3D12XBOX_BINNING_MODE_FORCE_BINNING_ON;
dpbb.BinSizeX = D3D12XBOX_BIN_SIZE_32_PIXELS;
dpbb.BinSizeY = D3D12XBOX_BIN_SIZE_32_PIXELS;
dpbb.ContextStatesPerBin = 1;
dpbb.PersistentStatesPerBin = 1;
dpbb.DisableStartOfPrimitive = FALSE;
dpbb.FPOVTokensPerBatch = 0;
dpbb.OptimalBinSelection = FALSE;
dpbb.FlushOnBinningTransition = TRUE;
dpbb.MappingMode = D3D12XBOX_BIN_MAPPING_MODE_NONE;
dpbb.FSRExpansionEnable = FALSE;
dpbb.MaxParameterAllocPerBatch = 16;
dpbb.MaxPrimitivesPerBatch = 32;

m_DPBB_On = ((dpbb.BinningMode == D3D12XBOX_BINNING_MODE_FORCE_BINNING_ON) || (dpbb.BinningMode == D3D12XBOX_BINNING_MODE_BINNING_ALLOWED));

pCmdList->SetDeferredPrimitiveBatchBinningX(&dpbb);
```
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


