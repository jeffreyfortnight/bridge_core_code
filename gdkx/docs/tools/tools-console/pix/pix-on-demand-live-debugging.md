---
author: deepabh
title: "PIX On-demand Live Debugging"
description: "Describes how live debugging can be done in PIX outside of hang scenarios"
kindex:
- Live shader debugging
- Real-time debugging
- Shader Debugging (HIX)
ms.author: deepabh
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX On-demand Live Debugging
On-demand live debugging can be used to debug Xbox GPU in real-time outside of hang and exception scenarios. Live shader debugging is supported in PIX starting with the June 2022 GDK and high-level shader language (HLSL) only debugging is supported starting with the October 2022 GDK, making PIX the single tool to profile, debug and diagnose the Xbox GPU. It can be enabled programmatically by calling [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) or [ID3D12CommandQueue::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12commandqueue/methods/id3d12commandqueue_enablelivedebuggingx). Live GPU debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.

> [!NOTE]
> Using this API to start live shader debugging removes the need to modify shader code to add __XB_DebugBreak() intrinsic and allows debugging shaders of a specific draw or dispatch.

Live shader debugging is a new functionality on Xbox Series X&#124;S and is available on validated and instrumented flavors of the graphics driver. 

<a id="ID4EYE"></a>

### Overview
On-demand live debugging can be used to see how the GPU is executing and to check the payload. Live GPU debugging is limited to shader debugging currently and can be used to check execution of a shader. A new [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) API is provided to enable live debugging whenever required. This API should be called before a draw or a dispatch whose shader needs to be debugged. This API is available on validated and instrumented flavors of the graphics driver as this is a developer feature. The API adds packets to flush all the previous shader waves and launch new shader waves in a halted state. This stops the GPU execution. The halt investigation library, hix_xs.dll is loaded that provides an opportunity to debug shaders in real-time. The Direct3D graphics driver unloads the halt investigation library and continues title execution after the live debug session ends creating zero impact of live debugging.


Direct3D graphics driver displays messages in Visual Studio Output window indicating the live debugging is in effect
```
!!! On-demand live debugging is in effect

+-----------------------------------------------------------------------------+
| Initializing GPU halt investigation library                                 |
+-----------------------------------------------------------------------------+
```
It then checks if shader waves are present.

<a id="ID4EYE"></a>

### HLSL Support
The live debugger in PIX displays HLSL code, DXIL and compiler options if PDBs are resolved. It uses the same mechanism for searching and loading shader PDBs that is used by GPU captures and HIX files in PIX. This includes all the improvements made in the March 2022 GDK around PDB resolution. HLSL live debugging is supported starting with the October 2022 GDK.

<a id="ID4EYE"></a>

### Starting the Debug Session
You can start the debug session by having PIX open and connected to your console. If the GPU is halted with shader waves present, you will see a message in the devkit panel and the **Live Shader Debug** tile in PIX will be enabled. 

![Start Live Debugging in PIX Devkit Message](HIXL_PIX_Start_Debug_Session_Message.png)

If you have a Visual Studio debugger attached, Direct3D graphics driver outputs messages in Visual Studio Output window if the live debug session can be started and breaks at a __debugbreak to notify you. 
```
+-----------------------------------------------------------------------------+
| Checking the possibility of live debugging                                  |
+-----------------------------------------------------------------------------+
Checking for the presence of shader waves...

Shader waves are present.
You can debug them live using PIX
See https://developer.microsoft.com/games/xbox/docs/gdk/live-debugging for live shader debugging details.

Continue (F5) here and start the live debug session in PIX.
```

Continue (F5) after the __debugbreak in the existing Visual Studio instance so that the debug server can be started. Note that the __debugbreak is skipped if [D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_BREAK](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/enums/d3d12xbox_report_gpu_halt_flags) flag is specified in the [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx) call. The debug server goes through the existing shader waves and tries to find a wave that matches the parameters passed to the [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) API. The debug server unhalts the waves if a matching wave is not found. It then goes through the newly launched shader waves and continues searching a matching wave. A message is displayed in the Visual Studio output window when a matching wave is found:

```
WaveID that matches parameters passed to EnableLiveDebuggingX API: 0x200
You can attach the shader debugger now.
```
Launch PIX and use the **Live Shader Debug** tile to start shader debugging in real-time. Note that this tile is enabled only when a matching wave is found and the title is using June 2022 or newer GDK.

![Start Live Debugging in PIX](HIXL_PIX_Start_Debug_Session.png)

<a id="ID4EYE"></a>

### On-demand Live Shader Debugging
The live shader debug session starts if a shader wave that matches the parameters passed to [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) is found. Live shader debugging in PIX looks very similar to offline shader debugging in GPU captures and provides a unified experience of debugging shaders. The Shader Info panel on the left-hand side displays information such as the shader stage, source files, GPU instructions, DXIL and compiler options of the currently selected shader wave. When PDBs are resolved, the main window displays color coded shader source code. It also shows the current location of the Program Counter (PC) in the shader. The toolbar at the top provides buttons to perform various debugging actions including jumping to the current location, stepping through the shader, resolving PDBs, toggling inline source and stopping the debug session.

![On-demand Live Debug Session with HLSL](ODLD_PIX_Session_HLSL.png)

When GPU instructions are selected, the main window displays color coded shader instructions along with labels, and instruction offsets and byte codes on the right as comments. It also displays inline HLSL statements that map to a set of shader instructions.

![On-demand Live Debug Session with instructions](ODLD_PIX_Session.png)

Starting with the March 2024 GDK, hovering over a GPU instruction will show instruction documentation in the tooltip.

Starting with the June 2024 GDK, you can right click on a SGPR range that corresponds to a texture, buffer, or sampler descriptor in VMEM and SMEM instructions and use the **decode as descriptor** menu item to automatically navigate to the GPR Decoder and view the selected SGPRs as the corresponding descriptor type. Please note that it's up to the user to determine whether the captured SGPR values can be interpreted as a descriptor. 

![Decode as descriptor](ODLD_Decode_Descriptor.png)

The Invocations view lists all the shader waves active at the time of the halt. It also lists all the threads/lanes in a wave. Lane 0 is selected by default. A different lane can be selected using this view. Starting with the March 2024 GDK, this view also shows the current instruction pointer location in the PC column and if full PDBs are available, the corresponding HLSL source line. When multiple shader waves are present at the time of a halt, switching between them can be done using the same view:

![Switching between shader waves](HIXL_PIX_Invocations.png)

Combined ES+GS and LS+HS waves are presented from the first part as debugging both the parts can be useful to understand the interaction and check issues, if any, in either part.

**Variables**

Local Variables and their values are displayed in the **Autos** window. 

![HLSL variables](ODLD_PIX_HLSL_Variables.png)

When GPU instructions are selected, it displays the current instruction pointer, current wave ID, wave type, exec, exec_lo, exec_hi, execz, scc, vcc, vcc_lo, vcc_hi, vccz, SGPRs and VGPRs. All exec* and vcc* variables are indexed and can be expanded to see values for individual active and inactive lanes. 

> [!NOTE]
> vccz might not be in sync with vcc if the shader has never written to vcc till that point. 

SQ registers - gpr_alloc, hw_id1, hw_id2, ib_dbg1, ib_sts, lds_alloc, m0, mode, status and trapsts are also displayed as special asm variables. 

System variables specific to the shader stage requested with [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) are also displayed in the **Autos** window.

![Compute Shader specific variables](ODLD_PIX_Shader_Stage_Variables.png)

SGPRs and VGPRs are also displayed as indexed variables. Starting with the March 2023 GDK, the "VGPRs" variable displays all VGPRs for the current lane. Prior to the March 2023 GDK, VGPRs are displayed in two ways. The "VGPRs" variable displays one VGPR for all lanes and does this for all VGPRs. The "VGPRs_per_lane" variable displays all VGPRs for one lane and does this for all the lanes.

One VGPR for all lanes:

![One VGPR for all lanes](HIXL_PIX_VGPRs.png)

All VGPRs for one lane:

![All VGPRs for one lane](HIXL_PIX_VGPRs_per_lane.png)

Variable names can also be typed in the **Watch** window. PIX helps as you type by providing IntelliSense.

Starting with the March 2023 GDK, the watch window can track variables and registers across multiple lanes. Adding the "VGPRs" variable to the **Watch** window and selecting the "ALL LANES" filter will show all VGPRs for all lanes.

![Live Debugging watch window](ODLD_PIX_Watch_Window.png)

The **Watch** window also supports showing a range of VGPRs and SGPRs. `v[start_reg_index:end_reg_index]` displays VGPR values starting from `start_reg_index` to `end_reg_index` for all filtered lanes.

![Multiple VGPRs with multiLane watch window](ODLD_PIX_VGPR_Range_Multilane_Watch.png)

Prior to the March 2023 GDK, `v[start_reg_index:end_reg_index](lane_id)` displays register values starting from `start_reg_index` to `end_reg_index` for `lane_id` lane.

![Multiple VGPRs](HIXL_PIX_VGPR_Range.png)

SGPR and VGPR values can be toggled between unsigned integer and hexadecimal display using the drop-down at the bottom. The corresponding float value is also displayed in the brackets.

Format specifier characters can also be used to format variable values. The following table describes format specifiers that can be used in PIX while debugging live.

| Specifier | Format | Original Watch Value | Value Displayed |
| --- | --- | --- | --- |
| x | hexadecimal integer | 0x8B800000 | 0x8b800000 |
| h | hexadecimal integer | 0x8B800000 | 0x8b800000 |
| hex | hexadecimal integer | 0x8B800000 | 0x8b800000 |
| X | uppercase hexadecimal integer | 0x8B800000 | 0x8B800000 |
| H | uppercase hexadecimal integer | 0x8B800000 | 0x8B800000 |
| xb | hexadecimal integer (without leading 0x) | 0x8B800000 | 8b800000 |
| Xb | uppercase hexadecimal integer (without leading 0x) | 0x8B800000 | 8B800000 |
| b | unsigned binary integer | 0x3B800000 | 0b00111011'10000000'00000000'00000000 |
| bb | unsigned binary integer (without leading 0b) | 0x3B800000 | 00111011'10000000'00000000'00000000 |
| bin | unsigned binary integer | 0x3B800000 | 0b00111011'10000000'00000000'00000000 |
| d | signed decimal integer | 0x8B800000 | -1954545664 |
| i | signed decimal integer | 0x8B800000 | -1954545664 |
| e | scientific notation | 0x3B800000 | 3.906250e-003 |
| f | floating point | 0x3B800000 | 0.003906 |
| g | shorter of scientific notation or floating point | 0x3B800000 | 0.00390625 |
| half | 16-bit floating point | 0x3B803B00 | { [0] = 0.87500, [1] = 0.93750 } |
| float16_t | 16-bit floating point | 0x3B803B00 | { [0] = 0.87500, [1] = 0.93750 } |
| float | 32-bit floating point | 0x3B800000 | 0.00390625000 |
| float32_t | 32-bit floating point | 0x3B800000 | 0.00390625000 |
| double | 64-bit floating point | 0x800e0410, 0x8047c8c0 | -2.6460786725960846e-307 |
| float64_t | 64-bit floating point | 0x800e0410, 0x8047c8c0 | -2.6460786725960846e-307 |
| int | 32-bit signed integer | 0x8B800000 | -1954545664 |
| int16_t | 16-bit signed integer | 0x3B803B00 | { [0] = 15104, [1] = 15232 } |
| int32_t | 32-bit signed integer | 0x8B800000 | -1954545664 |
| int64_t | 64-bit signed integer | 0x800e0410, 0x8047c8c0 | -9203166584400641008 |
| uint | 32-bit unsigned integer | 0x8B800000 | 2340421632 |
| uint16_t | 16-bit unsigned integer | 0x3B803B00 | { [0] = 15104, [1] = 15232 } |
| uint32_t | 32-bit unsigned integer | 0x8B800000 | 2340421632 |
| uint64_t | 64-bit unsigned integer | 0x800e0410, 0x8047c8c0 | 9243577489308910608 |
| bool | true or false | 0x3f800000 | true |
| dword | 32-bit unsigned integer | 0x8B800000 | 2340421632 |
| unsigned int | 32-bit unsigned integer | 0x8B800000 | 2340421632 |
| short | 16-bit signed integer | 0x8B800000 | { [0] = 0, [1] = -29824 } |
| ushort | 16-bit unsigned integer | 0x8B800000 | { [0] = 0, [1] = 35712 } |
| unsigned short | 16-bit unsigned integer | 0x8B800000 | { [0] = 0, [1] = 35712 } |
| f16 | 16-bit floating point | 0x3B803B00 | { [0] = 0.87500, [1] = 0.93750 } |
| f32 | 32-bit floating point | 0x3B800000 | 0.00390625000 |
| f64 | 64-bit floating point | 0x800e0410, 0x8047c8c0 | -2.6460786725960846e-307 |
| i4 | 4-bit signed integer | 0x3B803B00 | { [0] = 0, [1] = 0, [2] = -5, [3] = 3, [4] = 0, [5] = -8, [6] = -5, [7] = 3 } |
| i8 | 8-bit signed integer | 0x3B803B00 | { [0] = 0, [1] = 59, [2] = -128, [3] = 59 } |
| i16 | 16-bit signed integer | 0x8B800000 | { [0] = 0, [1] = -29824 } |
| i32 | 32-bit signed integer | 0x8B800000 | -1954545664 |
| i64 | 64-bit signed integer | 0x800e0410, 0x8047c8c0 | -9203166584400641008 |
| u4 | 4-bit unsigned integer | 0x3B803B00 | { [0] = 0, [1] = 0, [2] = 11, [3] = 3, [4] = 0, [5] = 8, [6] = 11, [7] = 3 } |
| u8 | 8-bit unsigned integer | 0x3B803B00 | { [0] = 0, [1] = 59, [2] = 128, [3] = 59 } |
| u16 | 16-bit unsigned integer | 0x8B800000 | { [0] = 0, [1] = 35712 } |
| u32 | 32-bit unsigned integer | 0x8B800000 | 2340421632 |
| u64 | 64-bit unsigned integer | 0x800e0410, 0x8047c8c0 | 9243577489308910608 |
| x4 | 4-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x0, [1] = 0x0, [2] = 0xb, [3] = 0x3, [4] = 0x0, [5] = 0x8, [6] = 0xb, [7] = 0x3 } |
| x8 | 8-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x00, [1] = 0x3b, [2] = 0x80, [3] = 0x3b } |
| x16 | 16-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x3b00, [1] = 0x3b80 } |
| x32 | 32-bit hexadecimal integer | 0x3B803B00 | 0x3b803b00 |
| x64 | 64-bit hexadecimal integer | 0x800e0410, 0x8047c8c0 | 0x8047c8c0800e0410 |
| xint | 32-bit hexadecimal integer | 0x3B803B00 | 0x3b803b00 |
| xint16_t | 16-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x3b00, [1] = 0x3b80 } |
| xint32_t | 32-bit hexadecimal integer | 0x3B803B00 | 0x3b803b00 |
| xint64_t | 64-bit hexadecimal integer | 0x800e0410, 0x8047c8c0 | 0x8047c8c0800e0410 |
| int4_t | 4-bit signed integer | 0x3B803B00 | { [0] = 0, [1] = 0, [2] = -5, [3] = 3, [4] = 0, [5] = -8, [6] = -5, [7] = 3 } |
| int8_t | 8-bit signed integer | 0x3B803B00 | { [0] = 0, [1] = 59, [2] = -128, [3] = 59 } |
| uint4_t | 4-bit unsigned integer | 0x3B803B00 | { [0] = 0, [1] = 0, [2] = 11, [3] = 3, [4] = 0, [5] = 8, [6] = 11, [7] = 3 } |
| uint8_t | 8-bit unsigned integer | 0x3B803B00 | { [0] = 0, [1] = 59, [2] = 128, [3] = 59 } |
| xint4_t | 4-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x0, [1] = 0x0, [2] = 0xb, [3] = 0x3, [4] = 0x0, [5] = 0x8, [6] = 0xb, [7] = 0x3 } |
| xint8_t | 8-bit hexadecimal integer | 0x3B803B00 | { [0] = 0x00, [1] = 0x3b, [2] = 0x80, [3] = 0x3b } |


Variable values can also be **edited** in the Watch window. The modified values are set on the GPU and the Watch and Autos windows display the GPU updated data. Editing values in all the formats is supported except inside the round brackets. Editing SQ registers is not supported at this point.

Starting with the March 2023 GDK, SGPRs and VGPRs are also displayed in the GPRs view. 

![Live Debugging GPRs window](ODLD_PIX_GPRs_Window.png)

Custom lane ranges can be added in the "Lane Range" text box. `[start_lane_index:end_lane_index]` displays lanes starting from lane `start_lane_index` to lane `end_lane_index`. Custom GPR ranges can be added in the "GPR Range" text box. `s[start_reg_index:end_reg_index]` displays SGPR `start_reg_index` through SGPR `end_reg_index` and `v[start_reg_index:end_reg_index]` displays VGPR `start_reg_index` through VGPR `end_reg_index`.

The GPR decoder can be used to decode a range of SGPRs and VGPRs into a variety of buffer formats. There is a toggle in the top toolbar to display the decoded values as raw or formatted. The formatted option is available for image, buffer, and sampler formats.

![Shader debugging GPR decoder](pix_gpu_shader_debugger_gpr_decoder.png)

These formats and additional syntax help are available in the **Syntax Help** entry in the **Buffer Format** panel.

![Buffer Format Panel](pix_buffer_format_panel.png)

**Breakpoints**

Breakpoints can be set or removed on any GPU instruction or any HLSL line with debug information in the forward direction by clicking in the far-left margin next to the instruction. Shader execution can be continued till the breakpoint by pressing the "Run" button or F5. Conditional breakpoints with complex expressions containing source or asm variables are also supported by the live debugger. A new Breakpoints view is available in the Live Debug layout to add conditions and disable/enable breakpoints.

![Breakpoints](HIXL_PIX_Breakpoints.png)

<a id="ID4EYE"></a>
### Debugging Related Shaders
Live shader debugging also gives you an opportunity to debug a shader that is called from the shader that is being currently debugged. e.g. you are taken into the fetch shader after stepping from s_swappc_b64 instruction in a HwVS, HwLS and HwHS.

![Debugging a fetch shader](ODLD_PIX_Fetch_Shader.png)

You are taken back to the next instruction in the original HwVS, HwLS or HwHS after stepping from s_setpc_b64 instruction at the end of the fetch shader.

Similarly, you are taken to a HwHS or HwGS after stepping from s_setpc_b64 instruction at the end of a HwLS or HwES respectively if it is a combined LS+HS or ES+GS wave. Note that these combined LS+HS and ES+GS waves are presented from the first part as debugging both the parts can be useful to understand the interaction and check issues, if any, in either part.

<a id="ID4EYE"></a>
### Ending  the Debug Session
A live debug session can be ended by closing the live debug session or pressing the "Stop" button on the toolbar. It can also be ended after execution of all the shaders is completed as a result of debugging. PIX shows this notification in that case:

![Shader execution completed](LDE_PIX_Session_End.png)

Direct3D graphics driver unloads hix_xs.dll and continues title execution without any perf impact.

<a id="remarks"></a>
## Remarks  
A hix dump is generated after the live debug session ends. But you can choose to not generate it and/or not terminate the title if you want it to continue execution after the live debug session ends. **Report GPU Halt** tile in the **Xbox Connection** panel added in the March 2024 GDK as well as [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx) added in the March 2023 GDK provide options to do that.

![Report GPU Halt in PIX](HIXO_Report_Gpu_Halt.png)

### Before the June 2024 GDK

For titles built with GDK versions prior to the June 2024 GDK, live shader debugging cannot be done if the required debug network port is not added. If you have a Visual Studio debugger attached, Direct3D graphics driver outputs messages to that effect in Visual Studio Output window.

Starting from the June 2023 GDK, an error is displayed in the **Live Shader Debug** tile in PIX if the required debug network port is not added.

![Error message when debug network port is missing](LDE_PIX_Debug_Port_Not_Open.png)

Prior to that, the debug session can be launched in PIX but an error is displayed if the required debug network port is not added.

![Error while connecting to debug server](HIXL_PIX_Error.png)

Debug network port 4711 needs to be added to MicrosoftGameConfig.mgc.

![Add debug network port](LDE_Debug_Port.png)

If MicrosoftGameConfig.mgc is not supported by the GDK you are using then add this snippet to the title's MicrosoftGame.Config file:
```
<DevelopmentOnly>
    <DebugNetworkPortList>
      <DebugNetworkPort>4711</DebugNetworkPort>
    </DebugNetworkPortList>
</DevelopmentOnly>
```
![Error while connecting to debug server](HIXL_PIX_Error.png)

Also note that the debug server displays this message in Visual Studio output window if a shader wave matching the parameters passed to [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) is not found.
```
Shader debugger cannot be started as no shader wave meeting the specified criteria was found.
```
Direct3D graphics driver unloads hix_xs.dll and continues title execution without any perf impact.

## See also  

  [Live Shader Debugging for Xbox Hang Investigation](../hix/live-debugging.md)

  [Live Debugging on Shader Exceptions](./pix.md)

  [Xbox console game development (environment and tools)](../_content/TOC.md)

