---
author: aablackm
title: "Hang Investigation for Xbox (HIX)"
description: "Describes how HIX is used for offline analysis of GPU hangs."
ms.assetid: d2d79238-0b0c-5f48-5bf3-851f5bf35491
kindex:
- Hang Investigation for Xbox (HIX)
- Xbox Hang Investigation Tool (XHIT)
- HIX, files
- GPU Hang Investigation
ms.author: deepabh
ms.topic: article
edited: 04/17/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Hang Investigation for Xbox (HIX)
Hang Investigation for Xbox (HIX) is used for offline analysis of GPU hangs.  

HIX is the new Xbox Hang Investigation Tool (XHIT) on Xbox Series X&#124;S.

<a id="ID4EYE"></a>

## Overview
When the GPU hangs, Direct3D graphics driver displays messages in Visual Studio Output window indicating the hang. 
```
!!! XBOX UMD FATAL ERROR: GPU has crashed

+-----------------------------------------------------------------------------+
| Initializing GPU halt investigation library                                 |
+-----------------------------------------------------------------------------+
```
If shader waves are present at the time of a hang, live shader debugging is provided to further assist with hang investigations starting from the April 2021 GDK. See [Live Shader Debugging for Xbox Hang Investigation](./live-debugging.md) for more details. After the live debug session ends or if shader waves are not present then callback functions (if set by the title) are invoked and a hang dump (.hix file) is created for offline analysis of GPU hangs. See [ID3D12Device::SetHangCallbacksX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx) for callback functions. 

Additional messages in Visual Studio Output window indicate the progress in hang dump creation.

```
Proceeding with dump file creation for offline hang analysis.
+-----------------------------------------------------------------------------+
| Writing GPU hang dump                                                       |
+-----------------------------------------------------------------------------+
Capturing a subset of MMIO registers at the start...
Capturing SQ dump...

Capturing GPU state...
Capture was taken from an Xbox Project Scarlett console.

No GCVM protection faults
No MMVM protection faults
No DCN VM protection faults
No ATC faults
No GCEA errors
No CP*_UTCL1_STATUS errors
No CP_HPD_UTCL1_ERROR errors

Capturing graphics command buffers...
Capturing SDMA...
Capturing async compute...
Capturing DDID buffers...
Capturing API objects...
Capturing SRA history...
Capturing a subset of MMIO registers at the end...
```

The hang dump (.hix file) is written to xd:\HIX as gpuhang-YYYY-MM-DD-hh-mm-ss.hix. xd:\HIX holds the latest 20 hix files. The latest hix file is also written to xd:\ drive as gpuhang-latest.hix.

GPU halt investigation library also performs some programmatic hang analysis 
```
The title command processor ME engine was waiting in an infinite loop for a memory location to
change value. The location is 0x01000006c0, and the wait was until the 64-bit value
at that location was >= the reference value (3 (0x3))
AND the mask (0xffffffffffffffff).
The current value at that memory location is 2 (0x2).
This could be caused by a fence deadlock, memory corruption, usage of the
InsertWaitOnMemory/Wait64BitValueX/Wait32BitValueX APIs, or a driver bug.

The fence location has no additional detail, because the HIX session either originated from
a D3D11 driver, or the fence debug info table was not captured at the time of the
crash. Only the D3D12 debug and instrumented drivers provide fence debug information.
In IB1 at VA 0x000000abc4
```

Note that this output is different for different types of GPU hangs.

After creation of the hang dump, Direct3D graphics driver stops at a __debugbreak to give developers a chance to inspect the title before terminating it. Here is how the CallStack looks like when the driver is broken at this __debugbreak:

![HIX CallStack at debugbreak](HIXO_CallStack.png)

The hix file can be opened in PIX to do deeper postmortem analysis. The **Xbox Connection** panel shows a **New GPU hang dump detected** notification and an **Actions** link.
Select this link to expand the **GPU Hang Dump** panel. This panel displays the time stamp of the dump. To open the dump, select the **Open** button.

![Hang Dump Notification in PIX](HIXO_Hang_Dump_Notification.png)

The hix file can also be sent to the Hang Investigation Support alias, hixsupport@microsoft.com for further assistance.

Starting with the March 2024 GDK, GPU halts can be reported directly from PIX before adding code to check GPU heartbeat and to call the [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx) API. The **Xbox Connection** panel shows a **Report GPU Halt** tile with additional options to allow live debugging, creating a hang dump, and/or terminating the title.

![Report GPU Halt in PIX](HIXO_Report_Gpu_Halt.png)

<a id="deeperHIXO"></a>

## Deeper Offline Hang Investigation
PIX opens hang dump (.hix) files, performs auto-analysis to identify the hang and allows deeper analysis to root cause the source of the hang. Deeper analysis can be done using various HIX views.

<a id="mainViews"></a>

### Main HIX views

Here is a screenshot showing the main views in HIX.

![Shader infinite loop overview](HIXO_Shader_InfiLoop_Overview.png)

<a id="HangSummary"></a>

#### Hang Summary
The Hang Summary view shows auto-identified hang type and provides details such as the Engine Context and Event ID or Global ID that might have caused the hang. It also points to various views that can help in the investigation. If shaders are present at the time of the hang then their hash and base addresses are also displayed in this view starting with the October 2023 GDK.

<a id="Checklist"></a>

#### Checklist
This was added in the October 2023 GDK and displays all the checks that have been automatically performed by HIX as part of hang analysis. This gives a better insight into all the things that went wrong and might have contributed to the hang. The description of each check shows what can cause the check to fail. The failed check also provides details such as a shader hash and/or a Global ID. This should help further reduce the time spent in hang investigation. 

<a id="ID4ECE"></a>

#### Event List
The Event List view shows hierarchy of events that include PIX markers, API calls and driver events. It also provides a way to switch between the engine contexts such as graphics, async compute and SDMA that were present at the time of the hang. This view is exactly same as the one in PIX GPU captures. However, all the events of interest from last completed draw/dispatch to first incomplete draw/dispatch are automatically selected in the event list after opening the hang dump. This makes insepcting the command disassembly of those events easier. 

<a id="ID4ECE"></a>

#### Event Details
The Event Details view shows parameter values including flags, array elements and Direct3D structures of the selected API event. Inspecting these values sometimes gives a clue in the GPU hang being investigated. This view is also exactly same as the one in PIX GPU captures.

<a id="ID4ECE"></a>

#### Command Disassembly
The Command Disassembly view is also an important view that lists all the packets that were executed as part of the selected Global ID. Packet information includes packet address, offset, opcode, packet dwords and values. An Error column is also displayed if packets with errors are present for the selected Global ID. Inspecting these errors sometimes gives a clue in the GPU hang being investigated. This view is similar to the one in PIX GPU captures.

It also provides a way to display entire command disassembly for the selected engine context or the hang dump which sometimes helps with hang investigations.

![Command Disassembly Options](HIXO_Cmd_Disasm_Options.png)

<a id="shaderHangs"></a>

### Shader Hangs

The GPU might hang due to shader issues such as an infinite loop or stuck shader waves. A shader can get stuck on a deadbeef, garbage, export of memory instruction. It can also get stuck if it needs scratch memory but none is configured. Here are some HIX views that are helpful in investigating shader related hangs.

![Shader infinite loop details](HIXO_Shader_InfiLoop_Details.png)

<a id="ID4ECE"></a>

#### Shader Locations
Context Location view is renamed to Shader Locations view and revamped in October 2021 GDK. It shows information of shader waves that were present at the time of a hang in a table. This information includes the waveId, SE index, SA index, WGP index, SIMD index, wave index, wave type, VMID, pipe ID, context ID, wave32/64, current instruction pointer (PC), next instruction, exec mask, SGPR and VGPR count and current instruction. An ERR column is also added to the table to report a fatal error, if any, and an EXCP column is added to list exceptions hit, if any. Tooltips are present for the table headers and sorting is provided on the PC column. Links are also provided in the PC column to easily jump to the corresponding GPU instruction. Inspecting this information gives a clue in investigating shader related hangs.

<a id="ID4ECE"></a>

#### GPRs
The GPRs view shows SGPRs and VGPRs of the shader wave specified with a wave ID. It is populated by default with the first active wave ID starting from October 2021 GDK. VGPRs are listed for all 32 or 64 threads based on if the shader wave is wave32 or wave64. Inspecting these values might give a clue in investigating shader related hangs.

The GPRs view supports filtering by active and inactive lanes and custom filtering of lane and GPR ranges starting with the March 2023 GDK. `v[start_reg_index:end_reg_index]` displays VGPR values starting from VGPR `start_reg_index` to `end_reg_index` and `s[start_reg_index:end_reg_index]` displays SGPR values from SGPR `start_reg_index` to `end_reg_index`. `[start_lane_index:end_lane_index]` displays the SGPR and VGPR values for lanes `start_lane_index` through `end_lane_index`.

Starting with the March 2022 GDK, the GPR Decoder can be used to decode a range of SGPRs and VGPRs into a variety of buffer formats. There is a toggle in the top toolbar to display the decoded values as raw or formatted. The formatted option is available for image, buffer, and sampler formats and is helpful in investigating hangs caused by descriptor corruption.

![Descriptor Corruption in GPR Decoder](HIXO_DescriptorCorruption_GPRDecoder.png)

These formats and additional syntax help are available in the **Syntax Help** entry in the **Buffer Format** panel.

![Buffer Format Panel](pix_buffer_format_panel.png)

A new menu item is added in the October 2023 GDK for addresses in the GPR Decoder to navigate directly to the Memory View and automatically populate the size for buffer and image descriptors. This is available for both GPU captures and HIX.

<a id="ID4ECE"></a>

#### Shaders
The Shaders view shows a list of shader stages corresponding to the types of shader waves present at the time of a hang. It displays shader sources, GPU instructions, compiler options and DXIL for each selected shader stage just like GPU captures. Inline source in the shader disassembly is also supported. GPU instructions showing the current location of all active shader waves are highlighted. Locating HLSL code corresponding to the problematic GPU instructions can help fix the shader related hangs.

Starting with the March 2024 GDK, hovering over a GPU instruction will show instruction documentation in the tooltip.

Starting with the June 2024 GDK, full PDBs will automatically be generated from available slim PDBs if PIX can find the matching compiler used to compile the original shader. If the original compiler was not found and inline source is enabled, a notification banner will appear at the top of the GPU instructions and a link will be available to locate the original compiler and generate full PDBs. 

![Generate full PDBs notification](HIXO_Generate_Full_Pdb_Notification.png)

This feature can be enabled/disabled in the Settings tab under **GPU Hang Dumps > Automatically generate full PDBs when HIX file opens**.

<a id="ID4ECE"></a>

#### Shader Disassembly
The Shader Disassembly view is used only for back-compat hang dumps where the Shaders view is not available. The Shader Disassembly view shows GPU instructions of shader waves that were present at the time of a hang. GPU instructions showing the current location of all active shader waves are highlighted. Inspecting the current instruction and  instructions around it might give a clue in investigating shader related hangs.

Starting with the June 2024 GDK, you can right click on a SGPR range that corresponds to a texture, buffer, or sampler descriptor in VMEM and SMEM instructions and use the **decode as descriptor** menu item to automatically navigate to the GPR Decoder and view the selected SGPRs as the corresponding descriptor type. Please note that it's up to the user to determine whether the captured SGPR values can be interpreted as a descriptor. 

![Decode as descriptor](HIXO_Decode_Descriptor.png)

<a id="fenceHangs"></a>

### Fence Hangs
Fence related hangs is another common GPU hang category. Multiple fences with a circular dependency causing a fence deadlock, trying to write fence value to memory which is not GPU writable or waiting on a fence without signaling it are some of the causes of fence related hangs. Here are some HIX views that are helpful in investing these type of hangs.

![Fence Hang](HIXO_Fence_Hang.png)

<a id="ID4ECE"></a>

<a id="APIObjects"></a>

#### API Objects
The API Objects view lists fences and other API objects present at the time of a hang. Names of API objects are also displayed in this view. Use [ID3D12Object::SetName](/windows/desktop/api/d3d12/nf-d3d12-id3d12object-setname) method to name the API objects. To name a memory address that's used with custom synchronization (for example, [ID3D12GraphicsCommandList::Wait64BitValueX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_wait64bitvaluex)), use the [ID3D12Device::RegisterCustomFenceLocationX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_registercustomfencelocationx) API. This view is exactly same as the one in PIX GPU captures.

<a id="ID4ECE"></a>

#### Memory
The memory view shows contents of the memory at the time of a hang. It can be used to view the value of hanging fence by specifying fence address and size. It can be used to view PSO and other types of memory as well, if captured. See [Full Memory Hang Dump](#fullMemoryDump) for capturing more memory. This view is exactly same as the one in PIX GPU captures.

<a id="otherViews"></a>

### Other HIX views


<a id="ID4EYE"></a>

#### GPU Block Status  

The status of various hardware GPU blocks such as Title Graphics Pipe, System Graphics Pipe, Shader engines, Async Compute, and SDMA is displayed in the GPU Block Status view. This view is updated in October 2021 GDK to report shader wave fatal errors and page faults. It also has a glossary for all the acronyms used in the view.

<a id="ID4EYE"></a>

#### Command Disassembly (text)

Disassembly of graphics primary ring buffer (PRB), IB1, and IB2 is displayed in the text format in the Command Disassembly view. Disassembly of graphics IB1 buffers is done in reverse order of submission (that is, the most recently executed IB1 is listed first). Within each IB1, packets are listed from beginning to end, in recorded order. IB2 buffers referenced in each IB1 are disassembled in the order of discovery following their parent IB1.

<a id="ID4EYE"></a>

#### GPU State

Context registers for all eight contexts, title SH registers, async compute registers, System SH registers and registers of other GPU blocks are listed in the GPU State view. It's primarily for advanced debugging scenarios. 

<a id="ID4EYE"></a>

#### SRA History
A new SRA History view is added in October 2021 GDK to show a LRU list of processes and kickoffs on graphics, async compute and SDMA contexts.

<a id="ID4EYE"></a>

#### Screenshot
The screenshot view is now available for developer HIX files starting from the March 2024 GDK. 

<a id="devBlobs"></a>

## Developer Memory Blobs

<a id="attachBlobs"></a>

### Attaching Blobs
Developer memory blobs can be added to a hix file starting from June 2021 GDK. These blobs can be used by the developers during offline hang analysis. See [ID3D12Device8::AddBlobToGpuHangDumpX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device8/methods/id3d12device8_addblobtogpuhangdumpx) for more details on how to add blobs to a hang dump. Titles can call this API multiple times from the [D3D12XBOX_HANGBEGINCALLBACK](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx) function to add multiple blobs to the hang dump. Passing unique metadata for each blob helps identifying them easily during the offline hang analysis. A limit of 2 MB is enforced on the total sizes of blobs plus metadata.

These blobs are currently added to the hix files generated by the Direct3D graphics driver running in the GDK. They will also be added to the host generated hix files that are uploaded to Watson in the upcoming release. 

PIX lists down all the memory blobs in the "Section Indices" view.

![List of developer blobs](HIXO_ListOfBlobs.png)

<a id="inspectBlobs"></a>
### Inspecting Blobs
Memory blobs added to the hix file can be inspected in PIX. Memory view can be used after opening the hix file in PIX. Memory address and size in bytes need to be specified in order to view the contents. First 8 bytes represent the metadata and rest of them represent the blob contents. 

![Inspect developer blob](HIXO_InspectBlob.png)

Developer blobs can also be extracted from a hix file using the [HIX command Line Tool](hix.md#HixCmdLineTool) added in June 2021 GDK. Passing -devblobs to hix.exe outputs all blobs along with the metadata in a readable format.

e.g. Hix.exe -devblobs d:\HIX\ FenceDeadlock.hix
```
Blob0: Address = 0x200203000, Total Size = 72 bytes, Metadata = 0x48534232
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd
```

<a id="HixCmdLineTool"></a>
## HIX Command Line Tool
June 2021 GDK provides a command line tool called hix.exe to extract data in a hix file in a readable format. This data can be used by the title developers for further offline hang analysis.

Usage: hix.exe [options] <filename.hix>

Here are various options that can be passed to the tool

| Option | Description |
| -- | -- |
| -help or -? | print help message |
| -bucketize | display hang bucket type and name (defaults to -newBucketOnly) |
| -oldBucketOnly | (requires -bucketize): only use the old hang bucketizer |
| -newBucketOnly | (requires -bucketize): only use the new (June 2024) hang bucketizer |
| -bothBuckets | (requires -bucketize): print results from both old and new hang bucketizers |
| -disasm | disassemble all command buffers with one line summary per packet |
| -fulldisasm | disassemble all command buffers with full packet detail |
| -shaderdisasm | disassemble all shaders |
| -shaderhash | list address and hash of all shaders |
| -registers | display context, SH and video registers |
| -fences | display fence information. Both fence API objects and custom fence locations are included |
| -devblobs | output developer blobs along with the metadata |
| -summary | display hang summary |


<br/>Here is the output for some of the options:<br/>

hix.exe <b>-bucketize -bothBuckets</b> d:\HIX\InfiniteLoop.hix<br/>
```
Old Hang Bucket 0x40060000; Name 'Shader Spinning (likely in an infinite loop)'
Bucket 0x5a000080; Name 'HwHangBucket_ShaderInfiniteLoop_TitleCsGfx'
```

hix.exe <b>-devblobs</b> d:\HIX\FenceDeadlock.hix
```
Blob0: Address = 0x200203000, Total Size = 72 bytes, Metadata = 0x48534232
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 
0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd 0xcd
```

hix.exe <b>-disasm</b> d:\HIX\FenceDeadlock.hix
```
Sh memory (constant engine dump destination) base address: 0x00800b0000
+-----------------------------------------------------------------------------+
| Disassembly of graphics IB1 (indirect buffer level 1) buffers is done in    |
| reverse order of submission; i.e. the most recently executed IB1 is listed  |
| first. Within each IB1, packets are listed from begin to end, in recorded   |
| order. IB2 (indirect buffer level 2) buffers referenced in each IB1 are     |
| disassembled in order of discovery following their parent IB1. An IB2 that  |
| is referenced multiple times may be disassembled multiple times.            |
| Async compute and SDMA IB1 & IB2 buffers are disassembled in file order     |
| following the disassembly of graphics command buffers.                      |
| To disassemble just one IB, use the -selectib command line option.          |
+-----------------------------------------------------------------------------+
[Gfx CE/DE IB1 VA 0x02025942c0 size 47 (0x2f) dwords]
  0x00000: PIX Internal Begin API Capture
  0x00006: c0017900 IT_SET_UCONFIG_REG 
  0x00009: PIX Marker WaitOnFence
  0x0000b: c0079300 IT_WAIT_REG_MEM64 
  0x00014: PIX End API Capture
  0x00016: PIX End Event
  0x00018: PIX Internal Marker API Capture
  0x00021: c0009100 IT_SET_FAST_EOP_BASE_ADDRESS
â€¦â€¦.
```

hix.exe <b>-fences</b> d:\HIX\FenceDeadlock.hix
```
Fence: API obj address = 0x0000017066169090 Name = DeviceResources
Fence: API obj address = 0x0000017066169a50 Name = m_fenceGraphicsToComput
Fence: API obj address = 0x0000017066169bd0 Name = m_fenceComputeToDma
Fence: API obj address = 0x0000017066169a90 Name = m_fenceDmaToGraphics
Fence: API obj address = 0x0000017066169dd0 Name = fence
Custom Fence: Memory address = 0x0000000615800000 Name = goodFence
Custom Fence: Memory address = 0x0000000615a00000 Name = badFence
```

hix.exe <b>-fulldisasm</b> d:\HIX\FenceDeadlock.hix
```
Sh memory (constant engine dump destination) base address: 0x00800b0000
+-----------------------------------------------------------------------------+
| Disassembly of graphics IB1 (indirect buffer level 1) buffers is done in    |
| reverse order of submission; i.e. the most recently executed IB1 is listed  |
| first. Within each IB1, packets are listed from begin to end, in recorded   |
| order. IB2 (indirect buffer level 2) buffers referenced in each IB1 are     |
| disassembled in order of discovery following their parent IB1. An IB2 that  |
| is referenced multiple times may be disassembled multiple times.            |
| Async compute and SDMA IB1 & IB2 buffers are disassembled in file order     |
| following the disassembly of graphics command buffers.                      |
| To disassemble just one IB, use the -selectib command line option.          |
+-----------------------------------------------------------------------------+
[Gfx CE/DE IB1 VA 0x02025942c0 size 47 dwords]
[         0] 0xc0041000 IT_NOP                          = PIX Begin API Capture Wait
                                predicated              = False
                                shader_type             = GRAPHICS (0x0)
                                pm4_opcode              = 16 (0x10) (0.000000f)
                                pm4_count               = 4 (0x4) (0.000000f)
                                pm4_type                = 3 (0x3) (0.000000f)
[         4] 0x00001535                                 = 
                                display                 = USER (0x1)
                                bracket                 = USER (0x1)
                                event_id                = 339 (0x153) (0.000000f)
                                data                    = 0 (0x0) (0.000000f)
[         8] 0x609f7490                                 = 
[         c] 0x000002b7                                 = 
[        10] 0x00000003                                 = 
[        14] 0x00000000                                 = 
[        18] 0xc0017900 IT_SET_UCONFIG_REG              = CP_WAIT_REG_MEM_TIMEOUT = 0x00000000
                                predicated              = False
                                shader_type             = GRAPHICS (0x0)
                                pm4_opcode              = 121 (0x79) (0.000000f)
                                pm4_count               = 1 (0x1) (0.000000f)
                                pm4_type                = 3 (0x3) (0.000000f)
[        1c] 0x00000074     reg_offset                  = 0x0074
[        20] 0x00000000     CP_WAIT_REG_MEM_TIMEOUT     = 0x00000000
                                WAIT_REG_MEM_TIMEOUT    = 0 (0x0) (0.000000f)
â€¦â€¦â€¦â€¦â€¦â€¦â€¦
```

hix.exe <b>-registers</b> d:\HIX\FenceDeadlock.hix
```
+-----------------------------------------------------------------------------+
| Context Registers                                                           |
+-----------------------------------------------------------------------------+
                    Register Name Context0 Context1 Context2 Context3 Context4 Context5 Context6 Context7
                 CB_COLOR_CONTROL 00000000 00cc0011 00cc0011 00cc0011 00cc0020 00cc0011 00cc0011 00cc0011
                   CB_TARGET_MASK ffffffff ffffffff ffffffff ffffffff 0000000f ffffffff ffffffff ffffffff
         CB_RMI_GL2_CACHE_CONTROL 00550055 c0aa0055 00aa0055 c0aa0055 c0aa0055 00aa0055 00aa0055 00aa0055
                   CB_SHADER_MASK ffffffff 0000000f 0000000f 0000000f 0000000f 0000000f 0000000f 0000000f
                     CB_BLEND_RED 00000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000
                   CB_BLEND_GREEN 00000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000
                    CB_BLEND_BLUE 00000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000
                   CB_BLEND_ALPHA 00000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000
          CB_COVERAGE_OUT_CONTROL 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                CB_BLEND0_CONTROL 00000000 e5010501 80000000 e5010501 80000000 e5010501 e5010501 e5010501
                CB_BLEND1_CONTROL 00000000 e5010501 80000000 e5010501 00000000 e5010501 e5010501 e5010501
â€¦â€¦â€¦â€¦â€¦.
```

hix.exe <b>-shaderdisasm</b> d:\HIX\InfiniteLoop.hix
```
Shader Disassembly
// Shader Address: 0x05c0000500
// Shader Size: 488 bytes
// VGPRs: 4
// SGPRs: 128
// Wave64
shader main

  v_nop_xbox_data 0xfe3b3fc1, 0xedef9d6e                // 000000000000: D5803FC1 03FFFD3B EDEF9D6E
  v_nop_xbox_data 0x1dd0bcc3, 0x18a3a70c                // 00000000000C: D580BCC3 03FE3BD0 18A3A70C
  s_mov_b32     s12, s6                                 // 000000000018: BE8C0306
  s_movk_i32    s2, 0x00ff                              // 00000000001C: B00200FF
  s_and_b32     s2, s1, s2                              // 000000000020: 87020201
  s_mov_b32     s9, 0                                   // 000000000024: BE890380
  s_mov_b32     s1, 0                                   // 000000000028: BE810380
  s_mov_b32     s3, 32                                  // 00000000002C: BE8303A0
  s_lshl_b64    s[2:3], s[2:3], s3                      // 000000000030: 8F820302
  s_or_b64      s[0:1], s[2:3], s[0:1]                  // 000000000034: 88800002
  s_mov_b32     s0, lit(0x00040000)                     // 000000000038: BE8003FF 00040000
  s_or_b32      s13, s7, s0                             // 000000000040: 880D0007
  s_mov_b32     s14, -1                                 // 000000000044: BE8E03C1
  s_mov_b32     s15, lit(0x11014fac)                    // 000000000048: BE8F03FF 11014FAC
  s_mov_b32     s0, lit(0x00080000)                     // 000000000050: BE8003FF 00080000
  s_or_b32      s5, s5, s0                              // 000000000058: 88050005
  s_mov_b32     s6, -1                                  // 00000000005C: BE8603C1
  s_mov_b32     s7, lit(0x11014fac)                     // 000000000060: BE8703FF 11014FAC
  s_mov_b32     s0, 1                                   // 000000000068: BE800381
  s_mul_i32     s0, s8, s0                              // 00000000006C: 93000008
  v_mov_b32     v1, s0                                  // 000000000070: 7E020200
  v_add_nc_u32  v0, v0, v1                              // 000000000074: 4A000300
  v_nop                                                 // 000000000078: 7E000000
  buffer_load_dword  v1, v0, s[4:7], s9 idxen           // 00000000007C: E0302000 09010100
  buffer_load_dword  v0, v0, s[4:7], s9 idxen offset:4  // 000000000084: E0302004 09010000
  s_waitcnt     vmcnt(1)                                // 00000000008C: BF8C3F71
  v_cmp_ne_u32  s[0:1], -1, v1                          // 000000000090: D4C50000 000202C1
  s_and_saveexec_b64  s[0:1], s[0:1]                    // 000000000098: BE802400
  s_cbranch_execz  label_00EC                           // 00000000009C: BF880013
  s_mov_b64     s[2:3], exec                            // 0000000000A0: BE82047E
  s_mov_b64     s[8:9], exec                            // 0000000000A4: BE88047E
  s_branch      label_00B8                              // 0000000000A8: BF820003
  s_nop         0x0000                                  // 0000000000AC: BF800000
label_00B0:
  s_and_b64     exec, s[10:11], s[8:9]                  // 0000000000B0: 87FE080A
  v_mov_b32     v1, v2                                  // 0000000000B4: 7E020302
label_00B8:
  v_nop                                                 // 0000000000B8: 7E000000
  s_mov_b32     s10, 0                                  // 0000000000BC: BE8A0380
  buffer_load_dword  v2, v1, s[4:7], s10 idxen          // 0000000000C0: E0302000 0A010201
  buffer_load_dword  v0, v1, s[4:7], s10 idxen offset:4 // 0000000000C8: E0302004 0A010001
  s_waitcnt     vmcnt(1)                                // 0000000000D0: BF8C3F71
  v_cmp_eq_u32  s[10:11], -1, v2                        // 0000000000D4: D4C2000A 000204C1
  s_and_saveexec_b64  s[10:11], s[10:11]                // 0000000000DC: BE8A240A
  s_andn2_b64   s[8:9], s[8:9], exec                    // 0000000000E0: 8A887E08
  s_cbranch_scc1  label_00B0                            // 0000000000E4: BF85FFF2
  s_mov_b64     exec, s[2:3]                            // 0000000000E8: BEFE0402
label_00EC:
  s_mov_b64     exec, s[0:1]                            // 0000000000EC: BEFE0400
  s_mov_b32     s0, 0                                   // 0000000000F0: BE800380
  s_waitcnt     vmcnt(0)                                // 0000000000F4: BF8C3F70
  buffer_store_dword  v0, v0, s[12:15], s0              // 0000000000F8: E0700000 00030000
  v_nop                                                 // 000000000100: 7E000000
  v_nop                                                 // 000000000104: 7E000000
  s_endpgm                                              // 000000000108: BF810000
  s_code_end                                            // 00000000010C: BF9F0000
  s_code_end                                            // 000000000110: BF9F0000
  s_code_end                                            // 000000000114: BF9F0000
  s_code_end                                            // 000000000118: BF9F0000
  s_code_end                                            // 00000000011C: BF9F0000
  s_code_end                                            // 000000000120: BF9F0000
  s_code_end                                            // 000000000124: BF9F0000
  s_code_end                                            // 000000000128: BF9F0000
  s_code_end                                            // 00000000012C: BF9F0000
  s_code_end                                            // 000000000130: BF9F0000
  s_code_end                                            // 000000000134: BF9F0000
  s_code_end                                            // 000000000138: BF9F0000
  s_code_end                                            // 00000000013C: BF9F0000
  s_code_end                                            // 000000000140: BF9F0000
  s_code_end                                            // 000000000144: BF9F0000
  s_code_end                                            // 000000000148: BF9F0000
  s_code_end                                            // 00000000014C: BF9F0000
  s_code_end                                            // 000000000150: BF9F0000
  s_code_end                                            // 000000000154: BF9F0000
  s_code_end                                            // 000000000158: BF9F0000
  s_code_end                                            // 00000000015C: BF9F0000
  s_code_end                                            // 000000000160: BF9F0000
  s_code_end                                            // 000000000164: BF9F0000
  s_code_end                                            // 000000000168: BF9F0000
  s_code_end                                            // 00000000016C: BF9F0000
  s_code_end                                            // 000000000170: BF9F0000
  s_code_end                                            // 000000000174: BF9F0000
  s_code_end                                            // 000000000178: BF9F0000
  s_code_end                                            // 00000000017C: BF9F0000
  s_code_end                                            // 000000000180: BF9F0000
  s_code_end                                            // 000000000184: BF9F0000
  s_code_end                                            // 000000000188: BF9F0000
  s_code_end                                            // 00000000018C: BF9F0000
  s_code_end                                            // 000000000190: BF9F0000
  s_code_end                                            // 000000000194: BF9F0000
  s_code_end                                            // 000000000198: BF9F0000
  s_code_end                                            // 00000000019C: BF9F0000
  s_code_end                                            // 0000000001A0: BF9F0000
  s_code_end                                            // 0000000001A4: BF9F0000
  s_code_end                                            // 0000000001A8: BF9F0000
  s_code_end                                            // 0000000001AC: BF9F0000
  s_code_end                                            // 0000000001B0: BF9F0000
  s_code_end                                            // 0000000001B4: BF9F0000
  s_code_end                                            // 0000000001B8: BF9F0000
  s_code_end                                            // 0000000001BC: BF9F0000
  s_code_end                                            // 0000000001C0: BF9F0000
  s_code_end                                            // 0000000001C4: BF9F0000
  s_code_end                                            // 0000000001C8: BF9F0000
  s_code_end                                            // 0000000001CC: BF9F0000
  s_code_end                                            // 0000000001D0: BF9F0000
  v_illegal     v0, s1, v112                            // 0000000001D4: 0000E001
  v_illegal     v0, s0, v0                              // 0000000001D8: 00000000
  v_illegal     v0, s0, v0                              // 0000000001DC: 00000000
  v_illegal     v0, s0, v0                              // 0000000001E0: 00000000
  v_illegal     v0, s0, v0                              // 0000000001E4: 00000000
end
```

hix.exe <b>-shaderhash</b> d:\HIX\InfiniteLoop.hix
```
Shader Address: 0x05C0000500 Hash: c13f3bfe6e9defedc3bcd01d0ca7a318
```

hix.exe <b>-summary</b> d:\HIX\InfiniteLoop.hix
```
Compute shader on the graphics context was spinning (likely in an infinite loop)
and executing instruction at 0x503A03260

Please check shader wave information in the Shader Locations view,
SGPRs and VGPRs in the GPRs view, shader instructions and HLSL code
after resolving PDBs in the Shaders view. Ensure that input data to
the shader(s) is not corrupted.

Shader Information:
Shader Address: 0x0503A03200 Hash: 62c32b4d3a90871454ae208c67c09861


Might be completed dispatch(es) on the Graphics context: 3(HangInfiniteLoop::Render)

Further analysis is coming soon.

We hope this information helps you to investigate and fix the issue.
If investigation is unsuccessful, please contact
Hang Investigation for Xbox Support (hixsupport@microsoft.com) for further assistance.


Hardware Autocategorized Hang Type : HwHangBucket_ShaderInfiniteLoop_TitleCsGfx (0x5a000080)

Hardware Hang Details :


--------------------------------------------------------------------------------

Old Autocategorized Hang Bucket: 0x40060000; Name 'Shader Spinning (likely in an infinite loop)'

The sequencer indicates that a shader was spinning in an infinite loop.
The Shader Locations display can help locate the responsible shader.
Ensure that input data to the shader is not corrupted.


Graphics Pipe 0:
Last completed draw:
In PRB, Finished IB which was called from Offset=0x01fa: 0xc0023f00 (IT_INDIRECT_BUFFER) -> IB1 0x0401681320,0x28
First incomplete draw:
DDID Ring is empty; all draws seen by PFP have been completed.

Graphics Compute Pipe 0:
DDID Index 0xb3 : PM4 VMID  2, Addr 0x0603a00764:  Header 0xc0031501:  IT_DISPATCH_DIRECT: Done
DDID Index 0xb4 : PM4 VMID  2, Addr 0x0603a083d4:  Header 0x4002c400:  IT1_DISPATCH: Might-be-done

Page Table Setting Analysis Results:
No page table information is present in this hang dump.
```

<a id="HixInPartnerCenter"></a>
## HIX in Partner Center
HIX dumps are now available in Partner Center Health Analytics and are fully supported. This makes HIX files fully self-serviceable for all of you targeting Xbox Series X&#124;S consoles for your titles. This will provide an insight into retail GPU hangs customers are hitting, if any while playing your title.

You can access GPU hang information using the same top level Health page that you use to access CPU crash information.

![All crashes and hangs graph](HIXPC_AllCrashesGraph.png)

The Partner Center Health analytics suite features a new GPU Hang vertical that you can use to filter out non-GPU hang issues. This also allows you to see a trendline of the hangs.

![GPU hang graph](HIXPC_GpuHangsGraph.png)

The GPU hang information is displayed in the Failures pane in the bottom part of the same page. Hang dumps are now fully supported as a filter selection and can be identified in failure strings.

![List of GPU hangs](HIXPC_GpuHangList.png)

Your hangs are presented in descending order of severity. You can then select the desired GPU hang bucket link in the Failures pane to access the Failure Details page. 

![GPU hang failure details](HIXPC_FailureDetails.png)

You can see the log of the selected GPU hang in the Failure log pane on the same page. This shows the date and time of the hang, title version, device information and OS version.

![GPU hang failure detail log](HIXPC_FailureDetailsLog.png)

You can download individual packages with hang dumps using the Failure download link.

![GPU hang download](HIXPC_Download.png)

The downloaded package contains the HIX dump along with other metadata files. You can open the HIX dump in PIX to investigate the hang. You can also send it to the HIX Customer Support alias: hixsupport@microsoft.com

![GPU hang download contents](HIXPC_DownloadContents.png)

Note that the retail HIX files are smaller than the developer HIX files and should be considered as minidumps. They do not contain information such as API objects, VGPRs, PSO memory and extra memory captured in the full GPU hang dump with 'xbconfig fullgpuhangdump=true' setting.


<a id="remarks"></a>
## Remarks
The hang dump (.hix file) can be copied to a desired location using pDumpCallback. See [ID3D12Device::SetHangCallbacksX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx) for more details.

<a id="fullMemoryDump"></a>

### Full Memory Hang Dump
A full memory dump can be created on GPU hangs. xbconfig fullGpuHangDump=true needs to be set to enable this. Hix files generated on subsequent GPU hangs contain all the memory used by the title. This allows inspecting texture, descriptor and other type of memory using the Memory view and might provide an insight while investigating the cause of the hang. Full memory dumps can be disabled by setting xbconfig fullGpuHangDump=false.

<a id="Back-compat"></a>

### Back-compat Hangs
A hix file cannot be generated by the GDK Direct3D graphics driver if the title is built for Xbox One or Xbox One X and running in the back-compat mode on Xbox Series X&#124;S. However, there is another hix file generated by the host kernel mode driver and is copied to xd:\ drive as gpuhang-latest.hix in back-compat scenarios so that developers can investigate GPU hangs. Xbox Connection view notifies about this hix file and provides an option to open it in PIX just like in native mode. Note that this is a hix file generated on the recovery side and might be newer than the current GDK version. You can update GDK tools to the latest available version in that case.


To turn off writing of the hang dump (.hix file), see [ID3D12Device::SetHangCallbacksX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx). The return value from the callback determines the setting: 1 indicates that a dump file should be written out and 0 indicates that a dump file shouldn't be written out.   

<a id="ID4EQF"></a>



## See also  

  [Xbox console game development (environment and tools)](../_content/TOC.md)

  [PIX](../pix/pix.md)

