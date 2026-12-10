---
author: sdgmiller
title: "SetShaderScratchSpaceX (Xbox Series consoles)"
description: "Allows direct control of the SPI_TMPRING_SIZE and COMPUTE_TMPRING_SIZE registers and the graphics and compute rings, correspondingly."
kindex: ID3D12GraphicsCommandList6::SetShaderScratchSpaceX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::SetShaderScratchSpaceX (Xbox Series consoles)  

Allows direct control of the SPI_TMPRING_SIZE and COMPUTE_TMPRING_SIZE registers and the graphics and compute rings, correspondingly.

## Syntax  
  
```cpp
void SetShaderScratchSpaceX(  
         D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS Flags,  
         D3D12_GPU_VIRTUAL_ADDRESS Destination,  
         UINT64 SizeBytes,  
         UINT SizePerWaveInBytes  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS](../../../enums/d3d12xbox_set_shader_scratch_space_flags_xs.md)  
  
Choose either compute or graphics or both.
  
*Destination* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
Base address of the scratch space, must be 1KB aligned or null. Setting this value to null reprograms the currently set drivers' defaults.
  
*SizeBytes* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Size of the scratch space, 1KB aligned, must be 0 if the address is null.
  
*SizePerWaveInBytes* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Size of the scratch space per wave, must be 1KB aligned, must be smaller or equal to the total size of Scratch space and must be 0 if the address is null.
  
  
### Return value  
Type: void
  
  
## Remarks  

Our hardware supports pipelined changes to tmpring_size registers, but a full pipeline flush is needed when the underlying memory address for the scratch space is reused. This leads to the following: by default the graphics driver allocates a single scratch space for graphics and compute and sets the tmpring_size registers to only be able to accomodate a few waves per SIMD. This means that occupancy is low when scratch in the shaders is enabled. By default, due to having just a single compute allocation, async compute can't be used simultaneously with graphics compute which means shaders with scratch can't be used on async compute at all. Developers can override the scratch sizes via the specialized Xbox create device API but can't override that behaviour.

This API allows reprogramming that default behaviour such that higher occupancy and work overlap can be achieved on graphics and async compute. No synchronization is performed internally and no checks are made for memory pointers to avoid reuse, so it's very important that users implement their own synchronization to ensure no memory reuse happens when the tmpring_size register gets reprogrammed.

It is possible to query the per-wave required scratch size by using the following APIs
```cpp
UINT GetScratchSize(
    ID3D12PipelineState* pPso)
{
    ComPtr<ID3DBlob> blob;

    // Retrieve scratch size, if present
    HRESULT hr = pPso->GetInformationX(D3D12XBOX_PIPELINE_STATE_INFORMATION_TYPE_SCRATCH_SIZE_PER_WAVE_IN_UNITS_OF_256DW, 0, &blob);
    if (FAILED(hr))
        return 0;

    const UINT* pValue = (UINT*)blob->GetBufferPointer();

    return *pValue * 1024;
}
```

And here is an example of how it might be set, allowing for example 8 waves to share the scratch space (note that this is too few waves in practice)
```cpp
    const UINT scratchSizePerWaveBytes = GetScratchSize(pso.Get());
    const UINT scratchSize = scratchSizePerWaveBytes * 8;

    pCmdList->SetShaderScratchSpaceX(D3D12XBOX_SET_SHADER_SCRATCH_SPACE_FLAGS_GRAPHICS,
        pScratch0->GetGPUVirtualAddress(),
        scratchSize,
        scratchSizePerWaveBytes);
    pCmdList->SetPipelineState(pso.Get());
    pCmdList->DrawInstanced(128, 1, 0, 0);
```

And finally, the hardware doesn't support occupancy higher than 16 when SCRATCH_EN is enabled because tmpring_size programming doesn't allow specifying more than 32 waves per compute unit.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)  

  
  

