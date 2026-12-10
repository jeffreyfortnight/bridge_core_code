---
author: sdgmiller
title: "D3D12XBOX_DPBB_STATE (Xbox Series consoles)"
description: "Settings for Deferred Primitive Batch Binning (DPBB).  "
kindex:
- D3D12XBOX_DPBB_STATE
- DPBB, D3D12XBOX_DPBB_STATE
- Deferred Primitive Batch Binning, D3D12XBOX_DPBB_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DPBB_STATE (Xbox Series consoles)  

Settings for Deferred Primitive Batch Binning (DPBB).   

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DPBB_STATE {  
    D3D12XBOX_BINNING_FLAGS Flags;  
    D3D12XBOX_BINNING_MODE BinningMode;  
    D3D12XBOX_BIN_SIZE BinSizeX;  
    D3D12XBOX_BIN_SIZE BinSizeY;  
    UINT ContextStatesPerBin;  
    UINT PersistentStatesPerBin;  
    BOOL DisableStartOfPrimitive;  
    UINT FPOVTokensPerBatch;  
    BOOL OptimalBinSelection;  
    BOOL FlushOnBinningTransition;  
    D3D12XBOX_BIN_MAPPING_MODE MappingMode;  
    BOOL FSRExpansionEnable;  
    UINT MaxParameterAllocPerBatch;  
    UINT MaxPrimitivesPerBatch;  
} D3D12XBOX_DPBB_STATE  
```
  
### Members  
  
*Flags*  
Type: [D3D12XBOX_BINNING_FLAGS](../enums/d3d12xbox_binning_flags.md)  
  
Flags for the binning state.  
  
*BinningMode*  
Type: [D3D12XBOX_BINNING_MODE](../enums/d3d12xbox_binning_mode.md)  
  
Determines if DPBB should be used or not and what Scan Converter to use when DPBB is off.
  
*BinSizeX*  
Type: [D3D12XBOX_BIN_SIZE](../enums/d3d12xbox_bin_size.md)  
  
The bin size to use in pixels width.  
  
*BinSizeY*  
Type: [D3D12XBOX_BIN_SIZE](../enums/d3d12xbox_bin_size.md)  
  
The bin size to use in pixel height.  
  
*ContextStatesPerBin*  
Type: UINT  
  
Number of context states per bin (1-6). 
  
*PersistentStatesPerBin*  
Type: UINT  
  
Number of persistent states per bin (1 - 32).
  
*DisableStartOfPrimitive*  
Type: BOOL  
  
If set, prevent the Scan Converter from inserting fake primitives to a Depth Block (DB) if the primitive is culled to that DB (but not other DBs).
  
*FPOVTokensPerBatch*  
Type: UINT  
  
Number of First Primitive of Vector (FPOV) tokens allowed in a batch. Zero means no limit. (0-255)
  
*OptimalBinSelection*  
Type: BOOL  
  
Right and Bottom edge-on vertices do NOT create more bins if this TRUE.
  
*FlushOnBinningTransition*  
Type: BOOL  
  
If set to TRUE, when a transition from a binning enabled state to a binning disabled state is detected,
the binner stalls the input and flushes the batch instead of interleaving binned batches and non-binned batches.
  
*MappingMode*  
Type: [D3D12XBOX_BIN_MAPPING_MODE](../enums/d3d12xbox_bin_mapping_mode.md)  
  
Bin Sorter remapping mode.  
  
*FSRExpansionEnable*  
Type: BOOL  
  
Flexible Scale Rasterization Enable mode.  
  
*MaxParameterAllocPerBatch*  
Type: UINT  
  
Maximum amount of parameter storage allowed per batch. In units of Parameter cache lines divided by two (groups of 16 vert-attributes).  
  
*MaxPrimitivesPerBatch*  
Type: UINT  
  
Maximum number of primitives in a batch. (1-65536)
  
## Remarks  
  
Encapsulates the state required for DPBB. Used in the [SetDeferredPrimitiveBatchBinningX](../interfaces/ID3D12GraphicsCommandList/methods/id3d12graphicscommandlist_setdeferredprimitivebatchbinningx.md) Command List API.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

