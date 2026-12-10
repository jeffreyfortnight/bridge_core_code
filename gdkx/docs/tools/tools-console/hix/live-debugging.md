---
author: aablackm
title: "Live Shader Debugging for Hang Investigation"
description: "Describes how live debugging can be done in PIX for real-time investigation of GPU hangs."
ms.assetid: d2d79238-0b0c-5f48-5bf3-851f5bf35491
kindex:
- Hang Investigation for Xbox (HIX)
- Live shader debugging
- Real-time debugging
- GPU Hang Investigation
- Shader Debugging (HIX)
ms.author: deepabh
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Live Shader Debugging for Hang Investigation
Live shader debugging can be used for real-time investigation of GPU hangs on Xbox. Live shader debugging is supported in PIX starting with the June 2022 GDK and HLSL-only live shader debugging is supported starting with the October 2022 GDK, making PIX the single tool to profile, debug and diagnose the Xbox GPU.

Live shader debugging is a new functionality on Xbox Series X&#124;S and is available on validated and instrumented flavors of the graphics driver. 

<a id="ID4EYE"></a>

### Overview
When the GPU hangs, Direct3D graphics driver displays messages in Visual Studio Output window indicating the hang.
```
!!! XBOX UMD FATAL ERROR: GPU has crashed

+-----------------------------------------------------------------------------+
| Initializing GPU halt investigation library                                 |
+-----------------------------------------------------------------------------+
```
If shader waves are present at the time of a hang, live shader debugging is provided to further assist with hang investigations starting from the April 2021 GDK. 


<a id="ID4EYE"></a>

### HLSL Support
The live debugger in PIX displays HLSL code, DXIL and compiler options if PDBs are resolved. It also displays inline HLSL statements that map to a set of shader instructions. It uses the same mechanism for searching and loading shader PDBs that is used by GPU captures and HIX files in PIX. This includes all the improvements made in March 2022 GDK around PDB resolution. HLSL live debugging is supported starting with the October 2022 GDK.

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

Here is how the CallStack looks like when the driver is broken at this __debugbreak:

![HIXL_Enable Live Debugging_CallStack](HIXL_EnableLiveDebugging_CallStack.png)


Continue (F5) after the __debugbreak in the existing Visual Studio instance so that the debug server can be started. Note that the __debugbreak is skipped if [D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_BREAK](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/enums/d3d12xbox_report_gpu_halt_flags) flag is specified in the [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx) call.

Launch PIX and use the **Live Shader Debug** tile to start shader debugging in real-time. Note that this tile is enabled only when there are shader waves present at the time of the hang and the title is using June 2022 or newer GDK.

![Start Live Debugging in PIX](HIXL_PIX_Start_Debug_Session.png)

<a id="ID4EYE"></a>

### Live Shader Debugging
Live shader debugging in PIX looks very similar to offline shader debugging in GPU captures and provides a unified experience of debugging shaders. The Shader Info panel on the left-hand side displays information such as the shader stage, source files, GPU instructions, DXIL and compiler options of the currently selected shader wave. When PDBs are resolved, the main window displays color coded shader source code. It also shows the current location of the Program Counter (PC) in the shader. The toolbar at the top provides buttons to perform various debugging actions including jumping to the current location, stepping through the shader, resolving PDBs, toggling inline source and stopping the debug session.

![Live Debug Session in PIX](HIXL_PIX_Live_Debug_Session_HLSL.png)

When GPU instructions are selected, the main window displays color coded shader instructions along with labels, and instruction offsets and byte codes on the right as comments. It also displays inline HLSL statements that map to a set of shader instructions.

![Live Debug Session in assembly in PIX](HIXL_PIX_Live_Debug_Session.png)

Starting with the March 2024 GDK, hovering over a GPU instruction will show instruction documentation in the tooltip.

Starting with the June 2024 GDK, you can right click on a SGPR range that corresponds to a texture, buffer, or sampler descriptor in VMEM and SMEM instructions and use the **decode as descriptor** menu item to automatically navigate to the GPR Decoder and view the selected SGPRs as the corresponding descriptor type. Please note that it's up to the user to determine whether the captured SGPR values can be interpreted as a descriptor. 

![Decode as descriptor](ODLD_Decode_Descriptor.png)

The Invocations view lists all the shader waves active at the time of the hang. It also lists all the threads/lanes in a wave. Lane 0 is selected by default. A different lane can be selected using this view. Starting with the March 2024 GDK, this view also shows the current instruction pointer location in the PC column and if full PDBs are available, the corresponding HLSL source line. When multiple shader waves are present at the time of a hang, switching between them can be done using the same view:

![Switching between shader waves](HIXL_PIX_Invocations.png)

Infinite loops, stuck shader and other shader issues can be easily seen by single stepping (Step Over(F10)) through GPU instructions.

**Variables**

Local Variables and their values are displayed in the **Autos** window. 

![HLSL variables](HIXL_PIX_HLSL_Variables.png)

When GPU instructions are selected, it displays the current instruction pointer, current wave ID, wave type, exec, exec_lo, exec_hi, execz, scc, vcc, vcc_lo, vcc_hi, vccz, SGPRs and VGPRs. All exec* and vcc* variables are indexed and can be expanded to see values for individual active and inactive lanes. 

> [!NOTE]
> vccz might not be in sync with vcc if the shader has never written to vcc till that point. 

SQ registers - gpr_alloc, hw_id1, hw_id2, ib_dbg1, ib_sts, lds_alloc, m0, mode and status are also displayed as special asm variables. 

![exec_hi in Watch window](HIXL_PIX_Exec.png)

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

It is possible to come out of an infinite shader loop after editing correct variables. Ability to detect that and allowing the title to continue instead of terminating it is coming soon.

**Breakpoints**

Breakpoints can be set or removed on any GPU instruction or any HLSL line with debug information in the forward direction by clicking in the far-left margin next to the instruction. Shader execution can be continued till the breakpoint by pressing the "Run" button or F5. Conditional breakpoints with complex expressions containing source or asm variables are also supported by the live debugger. A new Breakpoints view is available in the Live Debug layout to add conditions and disable/enable breakpoints.

![Breakpoints](HIXL_PIX_Breakpoints.png)

Live debugging session can be ended by closing the live debug session or pressing the "Stop" button on the toolbar. Direct3D graphics driver continues by invoking callback functions (if set by the title) and creating the hang dump (.hix file). See [ID3D12Device::SetHangCallbacksX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_sethangcallbacksx) for callback functions. 


<a id="xbDebugBreak"></a>

### __XB_DebugBreak  

__XB_DebugBreak() intrinsic can be added to a shader for on-demand live debugging. __XB_DebugBreak() generates "s_sethalt 1" instruction which in turn stops shader execution. The GPU is halted in this scenario. Live Shader Debugging can be done by following the same steps mentioned above. "Shader Assert" case in the GpuHang sample demonstrates conditional usage of __XB_DebugBreak().  

> [!NOTE]  
> A better way of debugging a shader on-demand is using [ID3D12GraphicsCommandList6::EnableLiveDebuggingX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12graphicscommandlist6/methods/id3d12graphicscommandlist6_enablelivedebuggingx) On-demand live debugging documentation can be found [here](../pix/pix-on-demand-live-debugging.md)


<a id="remarks"></a>

## Remarks  
You may choose to not debug live and directly create a hang dump. **Report GPU Halt** tile in the **Xbox Connection** panel added in the March 2024 GDK as well as [ReportGpuHaltX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/interfaces/id3d12device11/methods/id3d12device11_reportgpuhaltx) added in the March 2023 GDK provide an option to do that.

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

## See also  

  [Offline Hang Investigation for Xbox](./hix.md)

  [Live Debugging on Shader Exceptions](../pix/pix-shader-exceptions-live-debugging.md)

  [On-demand Live Debugging in PIX](../pix/pix-on-demand-live-debugging.md)
  
  [Xbox console game development (environment and tools)](../_content/TOC.md)


