---
author: aablackm
title: "PIX Shader Debugging"
description: "PIX can be used to debug vertex shaders, pixel shaders, and compute shaders."
kindex:
- PIX Shader Debugging
- PIX, Shader Debugging
- Shader Debugging (PIX)
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Shader Debugging


To debug shaders, PIX needs to locate PDBs for the shaders. The HLSL Symbols Gaming eXtensions Development Kit (GXDK) sample demonstrates how to save PDBs to disk and make them available to PIX.   

   *  [Shader Debugger overview](#IDShaderDebugger)
   *  [Debugging vertex shaders](#ID4EY)  
   *  [Debugging pixel shaders](#ID4EOB)  


<a id="IDShaderDebugger"></a>



## Shader Debugger overview

In the Shader Debugger view (as shown in the following figure), you can look at the high-level shader language (HLSL) source, the GPU instructions generated for the shader at the current pipeline stage of the selected event, the Compiler Options that are used for the shader, and the intermediate byte code (DXBC or DXIL).

![PIX GPU Shader Debugger](pix_gpu_shader_debugger.png)

You can set breakpoints and step through the HLSL code, the GPU instructions, or the intermediate byte code. Starting with the March 2024 GDK, hovering over a GPU instruction will show documentation in the tooltip.

![PIX GPU Instruction Documentation Tooltip](pix_gpu_instruction_doc_tooltip.png)

If full PDBs are available and inline source is enabled (via the **Toggle inline source** button in the debugger toolbar), comments will be inserted into the disassembly showing the corresponding source locations. 

![PIX GPU Shader Debugger Inline Source](pix_gpu_shader_debugger_inline_source.png)

The [src] link represents the deepest level of the callstack and each successive [inl] link represents an inlined location at a higher level of the callstack. Hover over these links to quickly view the corresponding source.

![PIX GPU Shader Debugger Inline Source Tooltip](pix_gpu_shader_debugger_inline_source_tooltip.png)

> [!NOTE]
> You can modify the HLSL source, the GPU instructions, or the Compiler Options, and run your shader with the modifications. This feature is called [PIX Edit and Continue](../tools\tools-console\pix/pix.md).

The Autos and Watch views appear in the lower-left panel. They can be used to track shader variables. To add a watch for a variable, enter the name of the variable to be tracked in the **Watch** window. Starting with the March 2023 GDK, the watch window can be used to track variables and registers across multiple lanes. Custom lane ranges can be added in the Lane Range text box. `[start_lane_index:end_lane_index]` displays lanes starting from lane `start_lane_index` to lane `end_lane_index`. Keep in mind that the values are only available as long as the underlying shader registers are available.

![PIX GPU Shader Debugger Watch Window](pix_gpu_shader_debugger_watch.png)

Format specifier characters can also be used to format variable values in the Watch window. The following table describes format specifiers that can be used in PIX when debugging Xbox Series X&#124;S GPU captures.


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


Starting with the March 2023 GDK, SGPRs and VGPRs are also displayed in the GPRs view. 

![Live Debugging GPRs window](ODLD_PIX_GPRs_Window.png)

Custom lane ranges can be added in the "Lane Range" text box. `[start_lane_index:end_lane_index]` displays lanes starting from lane `start_lane_index` to lane `end_lane_index`. Custom GPR ranges can be added in the "GPR Range" text box. `s[start_reg_index:end_reg_index]` displays SGPR `start_reg_index` through SGPR `end_reg_index` and `v[start_reg_index:end_reg_index]` displays VGPR `start_reg_index` through VGPR `end_reg_index`.

The GPR decoder can be used to decode a range of SGPRs and VGPRs into a variety of buffer formats. There is a toggle in the top toolbar to display the decoded values as raw or formatted. The formatted option is available for image, buffer, and sampler formats.

![Shader debugging GPR decoder](pix_gpu_shader_debugger_gpr_decoder.png)

These formats and additional syntax help are available in the **Syntax Help** entry in the **Buffer Format** panel.

![Buffer Format Panel](pix_buffer_format_panel.png)

A new menu item is added in the October 2023 GDK for addresses in the GPR Decoder to navigate directly to the Memory View and automatically populate the size for buffer and image descriptors.

<a id="ID4EY"></a>



## Debugging vertex shaders  


Vertex shaders can be debugged through the Output entry under VS in the [Pipeline view](../tools\tools-console\pix/pix.md). Selecting a triangle on the mesh highlights the vertices of the triangle. To switch to the **Debug** tab and open the **Shader Debugger** view, select a vertex of interest, right-click it, and select **Debug This Vertex**. 


<a id="ID4EOB"></a>



## Debugging pixel shaders  


To debug pixel shaders, either select a render target from the **Resources** tab or select a pixel in the texture under **PS**. In the **Pixel Details** tab, you should see a **Debug Pixel** button that takes you to the **Shader Debugger** view.

In the Pixel Details tab, you can see the Pixel History button as well. This gives you a list of draws that modified the selected pixel. Right-click the draw you want, and then select **Debug this pixel**. This also takes you to the **Shader Debugger** view.

> [!NOTE]
> If you start debugging through *Pixel Details* but select the pixel that wasn't modified on the selected Global ID, the debugger indicates that there are no invocations available. To guarantee that you get an invocation, go through the *Pixel History* because the pixel will be drawn at the Global ID selected from the history.


## Source Debugging Limitations

### Spilled Variables

If a shader uses a very large number of registers, some variables may be spilled to scratch memory. In such cases, the variables will not be inspectable in the shader debugger.

### Dead Code

Dead code is defined as **expressions and statements that do not contribute to the output of the shader**.

If a variable is used only in dead code, **it will not be available to inspect in the debugger**.

Example:

```
/*1*/  Texture1D<float> t0 : register(t0);
/*2*/  [RootSignature("DescriptorTable(SRV(t0))")]
/*3*/  float main() : SV_Target {
/*4*/    float a = t0[0] + 1; // DEAD CODE
/*5*/    float b = a + 1;     // DEAD CODE
/*6*/    float c = b * 2;     // DEAD CODE
/*7*/    return 0;
/*8*/  }
```

Lines 4, 5, 6 in the example are all dead code. As a result, `a`, `b` and `c` are not available to inspect in the shader debugger. To work around this limitation, `__XB_PreserveValue` can be used to force values to be preserved:

```
/*1*/  Texture1D<float> t0 : register(t0);
/*2*/  [RootSignature("DescriptorTable(SRV(t0))")]
/*3*/  float main() : SV_Target {
/*4*/    float a = t0[0] + 1;
/*5*/    float b = a + 1;
/*6*/    float c = b * 2;
/*7*/    __XB_PreserveValue(c);
/*8*/    return 0;
/*9*/  }
```

`c` will be available to inspect on line 7.

### "Last Used" Variable

After a variable has been used for the last time (in non-dead code), it is no longer guaranteed to be inspectable in the debugger.

```
/*1*/  Texture1D<float> t0 : register(t0);
/*2*/  [RootSignature("DescriptorTable(SRV(t0))")]
/*3*/  float main() : SV_Target {
/*4*/    float a = t0[0] + 1;
/*5*/    float b = a + 1;
/*6*/    float c = b * 2;    // `a` is no longer guaranteed inspectable
/*7*/    return c;           // `b` is no longer guaranteed inspectable
/*8*/  }
```

In the above example, if the debugger is stopped on line 6 or 7, `a` is no longer guaranteed to be inspectable, since line 5 was the last time `a` contributed to the output of the shader.

The reason for this is the compiler's agressive re-use of registers, even in non-optimized compilations. Inspecting variables spilled to scratch is not currently supported by the debugger, so the compiler tries to store as many variables as possible into registers.

`__XB_PreserveValue` can be used to workaround this issue:

```
/*1*/  Texture1D<float> t0 : register(t0);
/*2*/  [RootSignature("DescriptorTable(SRV(t0))")]
/*3*/  float main() : SV_Target {
/*4*/    float a = t0[0] + 1;
/*5*/    float b = a + 1;
/*6*/    float c = b * 2;       // `a` is available here
/*7*/    __XB_PreserveValue(a); // `a` is available here
/*8*/    return c; // `a` is no longer guaranteed available here.
/*9*/  }
```

## See also  
 [Using PIX with shaders](../tools\tools-console\pix/pix.md)

 [PIX](./pix-gpu-resources.md)



