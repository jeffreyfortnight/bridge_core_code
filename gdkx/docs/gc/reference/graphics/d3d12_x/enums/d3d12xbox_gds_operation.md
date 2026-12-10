---
author: sdgmiller
title: "D3D12XBOX_GDS_OPERATION (Xbox One family)"
description: "Specifies the read and write operations for Global Data Share (GDS)."
kindex: D3D12XBOX_GDS_OPERATION
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_GDS_OPERATION (Xbox One family)  

Specifies the read and write operations for Global Data Share (GDS).  

## Syntax  

```cpp
typedef enum D3D12XBOX_GDS_OPERATION
{  
    D3D12XBOX_GDS_OPERATION_DEFAULT = 0,  
    D3D12XBOX_GDS_OPERATION_READ_AT_EOS = 1,  
    D3D12XBOX_GDS_OPERATION_READ_AT_TOP = 2,  
    D3D12XBOX_GDS_OPERATION_WRITE_COPY_DATA_TO_CB = 3,  
    D3D12XBOX_GDS_OPERATION_WRITE_USE_DATA_BY_POINTER = 4,  
    D3D12XBOX_GDS_OPERATION_COMPUTE = 8,  
} D3D12XBOX_GDS_OPERATION  
```  

## Constants  

| Constant | Description |
| --- | --- |
| D3D12XBOX_GDS_OPERATION_DEFAULT | Reads are D3D12XBOX_GDS_OPERATION_READ_PIPELINED_AT_EOS. Writes are always at Top Of Pipe (TOP) with a copy; insert synchronization as needed. Indicates that the default is to be used: D3D12XBOX_GDS_OPERATION_READ_AT_EOS for ID3D12GraphicsCommandList::ReadGDSX, and D3D12XBOX_GDS_OPERATION_WRITE_COPY_DATA_TO_CB for ID3D12GraphicsCommandList::WriteGDSX. These settings most closely represent the default DirectX 12 behavior of SetUAV |  
| D3D12XBOX_GDS_OPERATION_READ_AT_EOS | Read GDS contents at the end of the shader, pipelined with rendering. Fences or WaitUntilIdle might be needed to ensure that the read reached memory. A read of GDS will be pipelined and will take place at the end of the shader (EOS).<br/><br/> If GPU urgently needs any read access to the written GDS data, then call InsertFence and InsertWaitOnFence to block the Command Processor (CP) until the EOS write is completed. <br/><br/>If the counters are to be read via the L2 cache (TCC), then a cache flush will be required. If the counters are to be read via the CP, then no cache flush will be required. If the written GDS data is used on the GPU far enough from where it's written, then no synchronization will be required, with the exception of a potential cache flush. |  
| D3D12XBOX_GDS_OPERATION_READ_AT_TOP | Read GDS at TOP. Indicates that a non-pipelined read of GDS will be performed by the CP at Top Of Pipe (TOP). This means that if there are any shaders in flight that modify GDS (for example, through UAV counters), then the read might produce unexpected results, because they will be a snapshot of the state of GDS during shader execution. If there are no shaders in flight that use GDS, then the results will be the same as those produced in the EOS case. The GPU write-read considerations applicable to D3D12XBOX_GDS_OPERATION_READ_AT_EOS are also applicable to D3D12XBOX_GDS_OPERATION_READ_AT_TOP. |  
| D3D12XBOX_GDS_OPERATION_WRITE_COPY_DATA_TO_CB | Write GDS at Top Of Pipe, but first copy the counter data to CB. Indicates that a GDS write can be performed only from a shader or the CP, so [WriteGDSX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_writegdsx.md) performs writes at TOP. When a copy is requested, the provided counter data is copied into the command buffer and the source pointer can be discarded. The pointer doesn't have to point to GPU-mapped memory. This essentially performs CPU-to-GDS copying. |  
| D3D12XBOX_GDS_OPERATION_WRITE_USE_DATA_BY_POINTER | Write GDS at Top Of Pipe; however, because the pointer is used, the title must track its lifetime and hazards. This constant indicates that a GDS write can be performed only from a shader or the CP, so [WriteGDSX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_writegdsx.md) performs writes at TOP. When a copy-by-pointer is requested, the provided counter data is used by the GPU when the packet gets to execute. This means that the title must track the hazards and lifetime of the pCounterValues pointer, and that the pCounterValue must be in the GPU-mapped memory; if this is not done, a GPU crash is likely. This type of copying is more suitable for GPU-to-GPU GDS. |  
| D3D12XBOX_GDS_OPERATION_COMPUTE | For end-of-shader (EOS) operations, specifies whether the operation is EOS compute or EOS graphics. This constant indicates that the packet is related to compute rather than graphics, which allows to distinguish between the end-of-shaders. |  

## Remarks  
  
`D3D12XBOX_GDS_OPERATION` specifies the read and write operations for Global Data Share (GDS).  
  
The following functions use this enumeration:  
  
* [ReadGDSX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_readgdsx.md)  
* [WriteGDSX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_writegdsx.md)  
  
Direct3D 12 does not perform any implicit GDS management, so the entire GDS space is available to the title. For more information about the destination pointer for the GDS data, see [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address).  

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

