---
author: sdgmiller
title: "SetupOrderedAppendCounterX (Xbox One family)"
description: "Sets up an Ordered Append counter, enabling shader threads to append data in the order of their launch."
kindex:
- ID3D12GraphicsCommandList::SetupOrderedAppendCounterX
- SetupOrderedAppendCounterX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetupOrderedAppendCounterX (Xbox One family)  

Sets up an Ordered Append counter, enabling shader threads to append data in the order of their launch.  

## Syntax  
  
```cpp
void SetupOrderedAppendCounterX(  
         UINT CounterIndex,  
         UINT RingBufferAvailableSpace,  
         UINT GdsAddressOfTheCounterDwords,  
         D3D12XBOX_ORDERED_APPEND_SHADER_STAGE ShaderStage,  
         UINT Enable,  
         UINT ReservedSetTo0  
)  
```  
  
### Parameters  
  
*CounterIndex* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
One of the eight hardware Ordered Append counters to be associated with a Global Data Share (GDS) location.  

*RingBufferAvailableSpace* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The size for the WRAP operation of the counter.  

*GdsAddressOfTheCounterDwords* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The offset from base 0 of the GDS memory with which the hardware Ordered Append counter is to be associated.  

*ShaderStage* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_ORDERED_APPEND_SHADER_STAGE](../../../enums/d3d12xbox_ordered_append_shader_stage.md)  
  
The shader stage as a **D3D12XBOX_ORDERED_APPEND_SHADER_STAGE** enumeration constant. Only the compute shader is currently supported; don't use the other enumeration constants.  

*Enable* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Indicates whether this counter is to be enabled or disabled.  

*ReservedSetTo0* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
This parameter is reserved; set it to zero.  
  
### Return valu

Type: void
  
## Remarks  
  
Ordered Append is a hardware feature of Xbox One similar to the D3D AppendBuffer. Ordered Append allows shader threads to append data in the order of their launch. It works by associating a DWORD in GDS with one of the eight hardware Ordered Append counters. In the shader, this functionality is triggered by using the **__XB_GdsOrderedCount** intrinsic; to support Ordered Append, **__XB_GdsOrderedCount** implements the **ds_ordered_count** instruction in the shader.
  
The following code shows an sample of a shader that compacts write indices and performs a write into an append buffer by using Ordered Append.
  
After this sample is run, the values in the **osb** buffer are scrambled and the values in the **asb** buffer will be ordered.

```cpp
AppendStructuredBuffer<uint>
asb : register(u1);
RWByteAddressBuffer          osb : register(u0);

#define OA_WVGLAG_NONE      0
#define OA_WVFLAG_RELEASE   1
#define OA_WVFLAG_DONE      2

#define OA_COUNTER_OP_ADD           0
#define OA_COUNTER_OP_EXCHANGE      1
#define OA_COUNTER_OP_CONDXCHG32    2
#define OA_COUNTER_OP_WRAP          3

uint __ConstructOAFlags(
uint gdsOffsetInDwords,
uint oaWaveFlag,
uint oaCounterOp)
{
    // Hidden parameter; top 16 bits can specify the byte offset into GDS.

    return (((gdsOffsetInDwords  & 0x3f) << 0) |
            ((oaWaveFlag         & 0x03) << 8) |
            ((oaCounterOp        & 0x03) << 10)) << 16;
}

[RootSignature("DescriptorTable(UAV(u0, numDescriptors=2), visibility=SHADER_VISIBILITY_ALL)")]
[numthreads(8, 8, 1)]
void main(uint3 dtid   : SV_DispatchThreadID)
{
    uint v = (dtid.x & 0xffff) + ((dtid.y & 0xffff) << 16);

    // Ordered Append

    // Determine the number of live threads.
    uint collapsedThreadIds = __XB_MBCNT64(uint2(0xffffffff, 0xffffffff));
    uint numLiveThreads = __XB_S_BCNT1_U64(__XB_Ballot64(true));

    // Always needs to be issued, to prevent GPU hang.
    // The CPU needs to configure the counter and call DispatchX.
    uint appendBase = __XB_GdsOrderedCount(
        numLiveThreads,
        __ConstructOAFlags(0x00, OA_WVFLAG_DONE, OA_COUNTER_OP_ADD));

    asb.Append(v);

    // It's okay to skip the write.
    if (numLiveThreads)
    {
        uint addr = 4 * (appendBase + collapsedThreadIds);
        osb.Store(addr, v);
    }
}  
```

The following shows the code-side setup required. To store the counter, this example uses the GDS slot with offset 0.

```cpp
UINT zero = 0;
pCmdList->WriteGDSX(0, 1, &zero, D3D12XBOX_GDS_OPERATION_DEFAULT);
pCmdList->SetupOrderedAppendCounterX(0, 1024, 0, D3D12XBOX_ORDERED_APPEND_SHADER_STAGE_CS, 1, 0);
pCmdList->SetComputeRootSignature(m_pRS);
pCmdList->SetPipelineState(m_pPSO);
pCmdList->SetComputeRootDescriptorTable(0, m_uavDescriptorHeap->GetGPUDescriptorHandleForHeapStart());
pCmdList->DispatchX(2, 1, 1, D3D12XBOX_DISPATCH_FLAG_FORCE_START_AT_000 |
                             D3D12XBOX_DISPATCH_FLAG_ENABLE_ORDERED_APPEND);
pCmdList->Close();  
```  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[WriteGDSX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)  
[SetComputeRootSignature](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-setcomputerootsignature) 
[SetPipelineState](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-setpipelinestate)  
[SetComputeRootDescriptorTable](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-setcomputerootdescriptortable)  
[DispatchX](./id3d12graphicscommandlist_dispatchx.md)  
[Close](../../id3d12xboxdmacommandlist/methods/id3d12xboxdmacommandlist_close.md)


