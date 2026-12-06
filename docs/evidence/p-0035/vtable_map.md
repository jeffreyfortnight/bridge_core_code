# P-0035 — console function-table map (from the trusted local header)

Source: `gdkx/Microsoft GDK__261000__xbox__include__gen9__d3d12_xs.h` (local, trusted).
MEASURED by parsing the header here; the image is never touched.

## Why a function table and not a COM vtable

The console objects are `D3DINTERFACE` structs whose FIRST member is `m_pFunction`, a pointer to a
table of function pointers (`D3D12DescriptorHeap_Function_Table`, `D3D12Device_Function_Table`).
`IGraphicsUnknown` = { m_pFunction @0, flags @8, m_RefCount @12 }. A wrapper that puts a pointer to an
array of code pointers at offset 0 is therefore compatible only while the table order matches.

Base prefix: IGraphicsUnknown (QueryInterface, AddRef, Release = 3) + D3D12Object
(GetPrivateData, SetPrivateData, SetPrivateDataInterface, SetName = 4) = **7**.

## ID3D12DescriptorHeap — slots 8..11

| slot | method |
|---|---|
| 8 (0x8) | GetDesc |
| 9 (0x9) | GetCPUDescriptorHandleForHeapStart |
| 10 (0xa) | GetGPUDescriptorHandleForHeapStart |
| 11 (0xb) | GetSamplerBorderColorTableX |

`GetDesc(pHeap, pDesc)` takes an OUT-PARAM (16 bytes: Type, NumDescriptors, Flags, NodeMask).
Our wrapper writes nothing there today — that is what P-0035 measures.

## ID3D12Device — slots 7..82

| slot | method |
|---|---|
| 7 (0x7) | GetNodeCount |
| 8 (0x8) | CreateCommandQueue |
| 9 (0x9) | CreateCommandAllocator |
| 10 (0xa) | CreateGraphicsPipelineState |
| 11 (0xb) | CreateComputePipelineState |
| 12 (0xc) | CreateCommandList |
| 13 (0xd) | CheckFeatureSupport |
| 14 (0xe) | CreateDescriptorHeap |
| 15 (0xf) | GetDescriptorHandleIncrementSize |
| 16 (0x10) | CreateRootSignature |
| 17 (0x11) | CreateConstantBufferView |
| 18 (0x12) | CreateShaderResourceView |
| 19 (0x13) | CreateUnorderedAccessView |
| 20 (0x14) | CreateRenderTargetView |
| 21 (0x15) | CreateDepthStencilView |
| 22 (0x16) | CreateSampler |
| 23 (0x17) | CopyDescriptors |
| 24 (0x18) | CopyDescriptorsSimple |
| 25 (0x19) | GetResourceAllocationInfo |
| 26 (0x1a) | GetCustomHeapProperties |
| 27 (0x1b) | CreateCommittedResource |
| 28 (0x1c) | CreateHeap |
| 29 (0x1d) | CreatePlacedResource |
| 30 (0x1e) | CreateReservedResource |
| 31 (0x1f) | CreateSharedHandle |
| 32 (0x20) | OpenSharedHandle |
| 33 (0x21) | OpenSharedHandleByName |
| 34 (0x22) | MakeResident |
| 35 (0x23) | Evict |
| 36 (0x24) | CreateFence |
| 37 (0x25) | GetDeviceRemovedReason |
| 38 (0x26) | GetCopyableFootprints |
| 39 (0x27) | CreateQueryHeap |
| 40 (0x28) | SetStablePowerState |
| 41 (0x29) | CreateCommandSignature |
| 42 (0x2a) | GetResourceTiling |
| 43 (0x2b) | GetAdapterLuid |
| 44 (0x2c) | CreatePlacedResourceX |
| 45 (0x2d) | CreateComponentPlacedResourceX |
| 46 (0x2e) | CreatePlacedShaderResourceViewX |
| 47 (0x2f) | CreatePlacedUnorderedAccessViewX |
| 48 (0x30) | CreateCommandQueueX |
| 49 (0x31) | SetDriverHintX |
| 50 (0x32) | SetHangCallbacksX |
| 51 (0x33) | ReportGpuHangX |
| 52 (0x34) | SetDebugFlagsX |
| 53 (0x35) | GetDebugFlagsX |
| 54 (0x36) | SetDebugCallbackX |
| 55 (0x37) | CreateDerivedGraphicsPipelineStateX |
| 56 (0x38) | SerializeGraphicsPipelineStateX |
| 57 (0x39) | DeserializeGraphicsPipelineStateX |
| 58 (0x3a) | EnableManualGraphicsTLBInvalidationX |
| 59 (0x3b) | GetDefaultMSAAParametersX |
| 60 (0x3c) | CreateGraphicsPipelineStateX |
| 61 (0x3d) | CreateSamplerX |
| 62 (0x3e) | CreateComputePipelineStateX |
| 63 (0x3f) | CreateDerivedComputePipelineStateX |
| 64 (0x40) | RegisterCustomFenceLocationX |
| 65 (0x41) | UnregisterCustomFenceLocationX |
| 66 (0x42) | SerializeComputePipelineStateX |
| 67 (0x43) | DeserializeComputePipelineStateX |
| 68 (0x44) | GetGpuHardwareConfigurationX |
| 69 (0x45) | SetDebugErrorFilterX |
| 70 (0x46) | CreatePlacedRawShaderResourceViewX |
| 71 (0x47) | CreatePlacedRawUnorderedAccessViewX |
| 72 (0x48) | SetGpuMemoryPriorityX |
| 73 (0x49) | CreateCommandListX |
| 74 (0x4a) | RegisterPagePoolX |
| 75 (0x4b) | UnregisterPagePoolX |
| 76 (0x4c) | CreateCommittedResourceX |
| 77 (0x4d) | CreateComponentPlacedResourceX1 |
| 78 (0x4e) | SetFrameIntervalX |
| 79 (0x4f) | ScheduleFrameEventX |
| 80 (0x50) | WaitFrameEventX |
| 81 (0x51) | GetFrameStatisticsX |
| 82 (0x52) | CreateCounterSetX |

## Slots our code dispatches that the header does NOT place there

- **0x85 (133)**: beyond the last entry of `D3D12Device_Function_Table` (slot 82). The
  calls look exactly like `CreatePlacedResourceX` (va, desc, state, clear, iid, out) and our handler
  works (30/30 textures created), so the image uses an EXTENDED device table whose layout we have not
  named yet. Recorded as UNKNOWN, not assumed.
- **0x56 (86)**: also beyond the table. STATUS called it SerializeGraphicsPipelineStateX, but the
  header puts that at slot 56. The earlier label mixed the
  decimal 86 with hex 0x56; the method name is unproven.

## Slots this wall uses

| slot | method | evidence |
|---|---|---|
| 14 (0xe) | CreateDescriptorHeap | D3D12Device_Function_Table + 7 |
| 15 (0xf) | GetDescriptorHandleIncrementSize | same |
| 8 | DescriptorHeap GetDesc (out-param) | D3D12DescriptorHeap_Function_Table |
| 9 | GetCPUDescriptorHandleForHeapStart (by value) | same |
| 10 | GetGPUDescriptorHandleForHeapStart (by value) | same |
| 11 | GetSamplerBorderColorTableX | same |
