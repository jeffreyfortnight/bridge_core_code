---
author: aablackm
title: "Xbox defines"
description: "Describes the special defines that can be used to control the compiler on Xbox."
kindex:
- Shader Compiler, Xbox defines
- NGG, Shader Compiler
- XIC (Xbox Iterative Compiler)#xboxic
- Xbox Iterative Compiler (XIC)#xboxic
- compiler, Xbox Iterative Compiler (XIC)#xboxic
- iterative, Xbox Iterative Compiler (XIC)#xboxic
- defines, Shader Compiler
ms.author: mdougher
ms.topic: article
edited: 11/07/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Using defines on Xbox

On Xbox One and Xbox Series X&#124;S, special defines are used to control the compiler in ways specific to the platform. You pass the Xbox-specific defines on the command line with the `-D` flag or pass the define in a DxcDefine structure when using the .dll interface.   

* [Tips on Minimizing Shader Binary Size](#ID4EWPA6)
* [Read-only shader defines](#ID4EXOAE)  
* [Stripping DXIL](#ID4E3JBE)  
* [Disabling precompilation on Xbox One](#ID4E3JAC)
* [Disabling precompilation on Xbox Series X&#124;S](#ID4E3JAX)  
* [Additional shader objects](#ID4EXMAE)  
* [Additional shader objects on Xbox One](#ID4EXMA4)
* [Sampler coordinate shader options](#ID4EWPAW)  
* [Performance Data](#ID4EWPA7)  
* [Xbox Iterative Compiler](#xboxic)  
* [Miscellaneous shader options](#ID4EWPAE)  
* [Miscellaneous shader options on Xbox Series X&#124;S](#ID4EWPA5)  

<a id="ID4EWPA6"></a>

## Tips on Minimizing Shader Binary Size

We do not recommend embedding debug information (.pdb) with the shader.  .pdbs should always be stored externally.

```cmd
-Zs -Fd "mypdb.pdb"
```

Reflection data can also be stored in an external file if it is not used at runtime.

```cmd
-Fre "myreflection.dat" -Qstrip_reflect
```

A root signature, if specified but not needed, can also be stripped.

```cmd
-Qstrip_rootsignature
```

On Xbox One and Xbox Series X&#124;S, we recommend fully precompiling shaders and [stripping DXIL](#ID4E3JBE).

```cmd
-D __XBOX_STRIP_DXIL
```

On Xbox One we recommend [disabling shader compilation](#ID4E3JAC) for unused stages.

```cmd
-D __XBOX_DISABLE_PRECOMPILE_*
```

On Xbox Series X&#124;S, precompilation for uncommon stages must be [explicitly enabled](#ID4E3JAX)   .

```cmd
-D __XBOX_PRECOMPILE_*
```

On Xbox One and Xbox Series X&#124;S, if sterilized PSO's are used, the shaders tied to the PSOs are of minimal binary size.  It is worth noting that in this case, even the .pdb name stored in the shader binary is not saved and we recommend allowing the compiler to name your .pdb the same as the shader hash value (by using .\ as the argument to -Fd) so that PIX can easily find your .pdb.

<a id="ID4EXOAE"></a>

## Read-only shader defines

<table>
<tr> <th>Define</th> <th>Description</th> </tr>
<tr> <td>__XBOX_ONE</td> <td>This define shouldn't be set by the developer. It's set by the Xbox One version of the d3dcompiler. </td> </tr>
<tr> <td>__XBOX_SCARLETT</td> <td>This define shouldn't be set by the developer. It's set by the Xbox Series X&#124;S version of the d3dcompiler. </td> </tr>
</table>


<a id="ID4E3JBE"></a>

## Stripping DXIL On Xbox

By default, when a shader is compiled on Xbox, the DXIL is saved with the shader. In this way, if there's a root signature mismatch at **CreateGraphicsPipelineState** time, we can recompile the shader on the console to match the new root signature. This recompilation is slow. If your engine can guarantee that there will be no root signature mismatches, you can strip the DXIL from your shaders by using the `__XBOX_STRIP_DXIL` flag, resulting in binary shaders that are much smaller.

> [!NOTE]
> Even with your DXIL stripped, it's possible to debug the shaders if .pdbs are generated. However, there's no IL stored with your shaders, which might result in difficulty debugging in the future. We strongly suggest that you generate .pdbs for all your shaders and archive them with your release build assets, especially if DXIL is stripped.

> [!NOTE]
> By default, whenever the Xbox driver compiles a shader from DXIL at runtime (either on the console or running on the PC for offline PSO creation) we print a warning.  For Xbox Series X&#124;S drivers, the warning can be disabled by creating an empty chicken bit file called xbsc_xs.dll.emit_xbsc_warnings_disable on the G:\ or D:\ drive of the console or next to xbsc_xs.dll on the PC to disable the warning.


<a id="ID4E3JAC"></a>

## Disabling precompilation on Xbox One  

Given that some shader types (vertex shader (VS), for example) can be used in many different ways by the hardware, depending on what other stages it's used with, DXCompiler (DXC) for Xbox precompiles your shader to work with any stage it might be used with. You can disable all or parts of this precompilation for unwanted usages. Instructions on how to do that are as follows.


### Types of shaders in Direct3D on XBox

There are six types of shaders currently implemented for Xbox One. The six shader types are the logical components used in Direct3D as shown in the following table.   

<table>
<tr> <th>

Shader name</th> <th>

Acronym</th> <th>

Description</th> </tr>

<tr> <td>Vertex Shader</td> <td>VS</td> <td>Runs one instance per vertex in a Single Instruction Multiple Data (SIMD)-like way. </td> </tr>

<tr> <td>Hull Shader</td> <td>HS</td> <td>Prepares data for tessellation. </td> </tr>

<tr> <td>Domain Shader</td> <td>DS</td> <td>Generates vertices from tessellated data. </td> </tr>

<tr> <td>Geometry Shader</td> <td>GS</td> <td>Runs on primitives and might produce zero or more output primitives. </td> </tr>

<tr> <td>Pixel Shader</td> <td>PS</td> <td>Runs one instance per pixel in a SIMD-like way. </td> </tr>

<tr> <td>Compute Shader</td> <td>CS</td> <td>A general-purpose shader program that uses no render state (e.g. a GPGPU shader). </td> </tr>
 </table>



There are seven shader types on the Xbox One GPU.

<table>
<tr> <th>

Shader name</th> <th>

Acronym</th> <th>

Description</th> </tr>

<tr> <td>Vertex Shader</td> <td>VS</td> <td>Not a direct match to Direct3D's VS.</td> </tr>

<tr> <td>Hull Shader</td> <td>HS</td> <td>Corresponds to Direct3D's HS.</td> </tr>

<tr> <td>Geometry Shader</td> <td>GS</td> <td>Corresponds to Direct3D's GS.</td> </tr>

<tr> <td>Pixel Shader</td> <td>PS</td> <td>Corresponds to Direct3D's PS.</td> </tr>

<tr> <td>Compute Shader</td> <td>CS</td> <td>Corresponds to Direct3D's CS.</td> </tr>

<tr> <td>Load Shader</td> <td>LS</td> <td>Direct3D doesn't have LS.</td> </tr>

<tr> <td>Export Shader</td> <td>ES</td> <td>Direct3D doesn't have ES.</td> </tr>
 </table>



There is no Domain shader on the GPU.   


There are a range of defines that can be used to disable the precompilation of a shader stage. The Direct3D software shaders previously listed often map to a single hardware shader stage, though the following table shows some of the more complex mappings.   

<table>
<tr> <th>

Direct3D process</th> <th>

Pipeline</th> <th>

  </th> <th>

  </th> <th>

  </th> <th>

  </th> <th>

  </th> </tr>

<tr> <th>

  </th> <th>

  </th> <th>

Step 1</th> <th>

Step 2</th> <th>

Step 3</th> <th>

Step 4</th> <th>

Step 5</th> </tr>

<tr> <td id="VSPS">Direct3D VS and PS only</td> <td> <b>Direct3D</b> </td> <td>VS</td> <td>PS</td> <td>  </td> <td>  </td> <td>  </td> </tr>

<tr> <td>  </td> <td> <b>GPU</b> </td> <td>VS</td> <td>PS</td> <td>  </td> <td>  </td> <td>  </td> </tr>

<tr> <td>  </td> </tr>

<tr> <td>Direct3D Geometry</td> <td> <b>Direct3D</b> </td> <td>VS</td> <td>GS</td> <td>PS</td> <td>  </td> <td>  </td> </tr>

<tr> <td>  </td> <td> <b>GPU</b> </td> <td>ES</td> <td>GS, VS</td> <td>PS</td> <td>  </td> <td>  </td> </tr>

<tr> <td>  </td> </tr>

<tr> <td id="VSHSDSPS">Direct3D Tessellation</td> <td> <b>Direct3D</b> </td> <td>VS</td> <td>HS</td> <td>DS</td> <td>PS</td> <td>  </td> </tr>

<tr> <td>  </td> <td> <b>GPU</b> </td> <td>LS</td> <td>HS</td> <td>VS</td> <td>PS</td> <td>  </td> </tr>

<tr> <td>  </td> </tr>

<tr> <td>Direct3D Tessellation and Geometry</td> <td> <b>Direct3D</b> </td> <td>VS</td> <td>HS</td> <td>DS</td> <td>GS</td> <td>PS</td> </tr>

<tr> <td>  </td> <td> <b>GPU</b> </td> <td>LS</td> <td>HS</td> <td>ES</td> <td>GS, VS</td> <td>PS</td> </tr>

<tr> <td>  </td> </tr>

<tr> <td>Direct3D Compute</td> <td> <b>Direct3D</b> </td> <td>CS</td> <td>  </td> <td>  </td> <td>  </td> <td>  </td> </tr>

<tr> <td>  </td> <td> <b>GPU</b> </td> <td>CS</td> <td>  </td> <td>  </td> <td>  </td> <td>  </td> </tr>
 </table>



This means that if, for example, the LS stage of tessellation is disabled, precompilation of the other hardware stages will still be generated.   


Disabling precompilation reduces the size of the code that's generated and could potentially increase efficiency. For example, if a vertex shader will never be used with tessellation, precompiling the LS is inefficient because the LS code will never be used. Set the following defines to 1 to disable the various shader stages, for example, to disable the LS stage in the game.hlsl shader.   

```cmd
dxc game.hlsl -T vs_6_0 -D __XBOX_DISABLE_PRECOMPILE_LS=1  
```

Alternatively, provide the defines in the following table to the dxcompilers define array. Don't set these defines in source code.   

<table>
<tr> <th>

Define</th> <th>

Description</th> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_LS </td> <td>Disable precompilation of the LS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_HS </td> <td>Disable precompilation of the HS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_HS_HSOFFCHIP </td> <td>Disable precompilation of shaders for HS_HSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_HS_HSALWAYSOFFCHIP</td> <td>Disable precompilation of shaders for HS_HSALWAYSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES </td> <td>Disable precompilation of the ES hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES_HSOFFCHIP </td> <td>Disable precompilation of shaders for ES_HSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES_GSONCHIP</td> <td>Disable precompilation of shaders for ES_GSONCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES_HSOFFCHIP_GSONCHIP</td> <td>Disable precompilation of shaders for ES_HSOFFCHIP_GSONCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES_HSALWAYSOFFCHIP</td> <td>Disable precompilation of shaders for ES_HSALWAYSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_ES_HSALWAYSOFFCHIP_GSONCHIP</td> <td>Disable precompilation of shaders for ES_HSALWAYSOFFCHIP_GSONCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_GS </td> <td>Disable precompilation of the GS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_GS_GSONCHIP</td> <td>Disable precompilation of shaders for GS_GSONCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS </td> <td>Disable precompilation of the VS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS_PSPRIMID </td> <td>Disable precompilation of shaders for VS_PSPRIMID hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS_HSOFFCHIP</td> <td>Disable precompilation of shaders for VS_HSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS_HSOFFCHIP_PSPRIMID</td> <td>Disable precompilation of shaders for VS_HSOFFCHIP_PSPRIMID hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS_HSALWAYSOFFCHIP</td> <td>Disable precompilation of shaders for VS_HSALWAYSOFFCHIP hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_VS_HSALWAYSOFFCHIP_PSPRIMID</td> <td>Disable precompilation of shaders for VS_HSALWAYSOFFCHIP_PSPRIMID hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_PS </td> <td>Disable precompilation of the PS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_PS_PSPRIMID</td> <td>Disable precompilation of shaders for PS_PSPRIMID hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE_CS </td> <td>Disable precompilation of the CS hardware stage.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE</td> <td>Disable precompilation of all shaders.</td> </tr>
 </table>


 <a id="ID4E3JAX"></a>

## Disabling precompilation on Xbox Series X&#124;S  

For Xbox Series X&#124;S, vertex and domain shaders are precompiled to output to pixel shaders by default only.  Any other precompilaiton must be explicelty enabled.


### Types of shaders in Direct3D for Xbox Series X&#124;S

Xbox Series X&#124;S supports the same shader stages that Xbox One does and adds and additional Mesh Shader stage.


<table>
<tr> <th>

Define</th> <th>

Description</th> </tr>

<tr> <td>__XBOX_PRECOMPILE_VS_PS </td> <td>Precompile VS to output to a PS (default).</td> </tr>

<tr> <td>__XBOX_PRECOMPILE_VS_PS_LGG </td>
  <td>
  Precompile Legacy VS even if NGG VS is enabled. Normally, enabling the NGG
  VS shader will disable the legacy variant. Use this define with
  `__XBOX_PRECOMPILE_VS_PS_NGG` to precompile both the Legacy VS and the NGG VS
  shader variants.
  </td>
</tr>

<tr> <td>__XBOX_PRECOMPILE_VS_PS_NGG </td>
  <td>
  Precompile NGG VS even if Legacy VS is enabled. Normally, enabling the
  Legacy VS shader will disable the NGG variant. Use this define with
  `__XBOX_PRECOMPILE_VS_PS_LGG` to precompile both the NGG VS and the Legacy VS
  shader variants.
  </td>
</tr>

<tr> <td>__XBOX_PRECOMPILE_VS_GS </td> <td>Precompile VS to output to a GS.</td> </tr>

<tr> <td>__XBOX_PRECOMPILE_VS_HS</td> <td>Precompile VS to output to a HS.</td> </tr>

<tr> <td>__XBOX_PRECOMPILE_DS_PS </td> <td>Precompile DS to output to a PS (default).</td> </tr>

<tr> <td>__XBOX_PRECOMPILE_DS_GS </td> <td>Precompile DS to output to a GS.</td> </tr>

<tr> <td> __XBOX_PRECOMPILE_NGG </td>
  <td>
  Precompile Next Generation Geometry (NGG) shader variants with culling
  and vertex processing optimizations. Without this define the Legacy shader
  variants are generated instead.

  Please refer to [NGG documentation](shader-compiler.md#NGGDocumentation) for
  more details regarding __XBOX_PRECOMPILE_NGG define
  </td>
</tr>

<tr> <td>__XBOX_PRECOMPILE_ALL_STAGES</td> <td>Precompile a shader for all output stages.</td> </tr>

<tr> <td>__XBOX_DISABLE_PRECOMPILE</td> <td>Disable precompilation of all shaders.</td> </tr>
 </table>

<a id="ID4EXMAE"></a>

## Additional shader objects 

All produced shader objects and their types can be seen in the disassembly listing by using dxctool (e.g. `dxc /dumpbin`). 

<table>

<tr> <td>__XBOX_ENABLE_PSPRIMID</td> <td>

This define must be used when compiling a VS that connects to a PS that takes
`SV_PrimitiveID` as an input. The define causes the VS to export the PrimitiveID
as an extra attribute that can be read by the PS. Without this define the PS
will not input the correct PrimitiveID value.

Note that using this define on the VS will cause it to request the PrimitiveID
as input from the hardware so that it can export it as an attribute. Enabling
PrimitiveID as input to the VS means that provoking vertices will not be allowed
to be de-duplicated (i.e. no vertex reuse), as the PrimitiveID is attached to
the provoking vertex of the associated triangle. This can sometimes result in
lower performance for workloads where vertex reuse is critical.

</td> </tr>
 </table>


<a id="ID4EXMA4"></a>

## Additional shader objects on Xbox One

If any of the defines in the following table are set, additional shader objects are produced on Xbox One

| Define | Description |
| --- | --- |
| __XBOX_ENABLE_HSOFFCHIP | Used with only hull or domain shaders to instruct these shaders to support off-chip tessellation. For more information, see [Tessellation](../../../features/graphics/directx/offchip-tesselation.md). |
| __XBOX_ENABLE_HSALWAYSOFFCHIP | Used with only hull or domain shaders to instruct these shaders to only use off-chip tessellation. For more information, see [Tessellation](../../../features/graphics/directx/offchip-tesselation.md). |
| __XBOX_ENABLE_GSONCHIP |Specifies that geometry shaders are compiled to use on-chip memory. |

 <a id="ID4EWPAW"></a>


## Sampler coordinate shader options 

A quad is a 2x2 array of lanes of pixel shader execution in a single wave.  Texture sampling instructions are dependent on the texture coordinates being calculated correctly for the entire quad.  Care must be taken in the shader to assure that texture coordinates are calculated for the entire quad in a consistent "quad uniform" fashion.

In many cases, such as when only one MIP level is available and point sampling is used, quad uniform calculations are not required.  Also, in many cases, the sample coordinate calculations are either lightweight or unlikely to provide a saving if done inside of a branch so they can be moved outside of a branch to assure consistency.  If the sample coordinate calculations are expensive and branching around them will result in significant performance improvements, the Wave Intrinsics can be used to assure quad uniformity.

By default, the Xbox compiler does not hoist (pull out of control flow) coordinate calculations that might affect performance and it will not sink (push into control flow) coordinate calculations that affect correctness.  The following flags modify this behavior.  

<table>
<tr> <th>Define</th> <th>Description</th> </tr>

<tr> <td>__XBOX_FORCE_COORD_CALC_HOIST</td><td>Forces the compiler to automatically "hoist" all sample coordinate calculations out of control flow which may fix some correctness issues for non quad uniform code but may also result in higher VGPR usage or slower performance</td> </tr>  
<tr> <td>__XBOX_ALLOW_COORD_CALC_SINK </td><td>Allows the compiler to "sink" some coordinate calculations aggressively into control flow even if it cannot guarantee quad uniform correctness, possibly leading to performance improvements </td></tr>

 </table>


<a id="ID4EWPA7"></a>

## Performance Data 

The following defines cause the compiler to save our or print additional performance data.

<table>
<tr> <th>Define</th> <th> Description</th> </tr>
<tr> <td>__XBOX_PERFORMANCE_DATA_JSON="&lt;file&gt;"</td><td>Generate performance data in JSON (can be "*stdout*" or "*stderr*")</td></tr>
<tr> <td>__XBOX_PERFORMANCE_DATA_MSGPACK="&lt;file&gt;"</td><td>Generate performance data in MsgPack</td></tr>
<tr> <td>__XBOX_PERFORMANCE_DATA_PDB</td><td>Generate performance data and store in PDB</td></tr>
<tr> <td>__XBOX_PERFORMANCE_DATA_DUMP="&lt;file&gt;"</td><td>
Print performance data (can be "*stdout*" or "*stderr*")<br>
Register pressure is printed for each basic block.  (A "basic block" is a sequence of code where control flow only happens before or after the instructions.)  Source code line numbers are also included for reference. <br>   
| or : -> Register is alive but not used <br>
r -> Regiser is read <br>
f -> Register is freed <br>
+ -> Register is written/allocated <br>
</td></tr>
<tr> <td>__XBOX_PERFORMANCE_DUMP_GPR_PRESSURE</td><td>
Specify which register pressure to print. <br>
0: no register pressure<br>
1: (default) SGPR + VGPR<br>
2: VGPR only, 3: SGPR only)
</td></tr>
</table>


<a id="xboxic"></a>

## Xbox Iterative Compiler

The Xbox Iterative Compiler (XIC) is a mode for compiling a shader multiple times with different options to improve the performance of the generated
shader.

It is built into dxc and the dxcompiler interface. It is disabled by default, but can be enabled by compiling a shader with the following define
__XBOX_XIC_ENABLE.

Note that enabling XIC will result in significantly longer compile times.

The following defines control the behavior of XIC.


<table>
<tr> <th>

Define</th> <th>

Description</th> </tr>


<tr> <td>__XBOX_XIC_ENABLE</td><td>
Enable Xbox Iterative Compiler (XIC).  <br>
0  - Disabled (default)<br>
1 (or defined) - Enabled
</td></tr>

<tr> <td>__XBOX_XIC_CURATED_LIMIT</td><td>
 Try up to N curated option combinations. May be used to increase or decrease the number of combinations attempted.<br>
Setting the limit to 0 (the default) will run a pre-configured number of combinations (currently 10).
</td></tr>

<tr> <td>__XBOX_XIC_EVAL_STRATEGY</td><td>
Select different strategies for statically evaluating the performance of compiled shaders.<br>
Valid options are <br>
0  - use the default strategy <br>
1  - use occupancy to compare shaders <br>
2  - require an occupancy increase before comparing instruction counts <br>
3  - use both occupancy and instruction counts to compare shaders <br>
Setting the strategy to 0 (the default) will use the required occupancy strategy (option 2).
</td></tr>

<tr> <td>__XBOX_XIC_ITER_LIMIT</td><td>
Do not run more than N iterations of the compiler. <br>
Setting the limit to 0 (the default) will run the full set of iterations. <br>
Setting the limit to 1 will not run any additional iterations and is
equivalent to compiling without xic enabled.
</td></tr>

<tr> <td>__XBOX_XIC_OPT_STRATEGY</td><td>
Select different strategies for choosing options to evaluate. <br>

Valid options are <br>
0  - use the default strategy <br>
1  - use greedy strategy with individual options <br>
2  - use a limited number of curated option combinations <br>
3  - use full set of curated option combinations <br>    

Setting the strategy to 0 (the default) will use the curated strategy
with a limited set of combinations (option 2).
</td></tr>

<tr> <td>__XBOX_XIC_OUTPUT_LOG</td><td>
Where to output the log messages from xic.  XIC reports which perforamnce flags are used for the most optimal result it was able to find.  Currently only "*stderr*" is supported. <br>
Setting the value to "" (the default) will disable log output.
</td></tr>

<tr> <td>__XBOX_XIC_OUTPUT_OPTIONS</td><td>
Where to output the perforamnce flags are used for the most optimal result which was found by xic. The perforamnce flags can be output to file, "*stderr*" and "*stdout*". <br>
One benefit is to output the perforamnce flags to an header file that can be included into shader code directly. <br>
 <br>
Setting the value to "" (the default) will disable log output.
</td></tr>

 </table>



<a id="ID4EWPAE"></a>


## Miscellaneous shader options 

The following miscellaneous defines are available on Xbox One and Xbox Series X&#124;S.


<table>
<tr> <th>

Define</th> <th>

Description</th> </tr>

<tr> <td>__XBOX_DX12_ROOT_SIGNATURE </td> <td>DX12 Root Signature String defined via a string.  Note that if a root signature is already defined using the HLSL RootSignature attribute it is overridden</td> </tr>

<tr> <td>__XBOX_INLINE_SOURCE  </td> <td>Prints source code inline with assembly when using dxc.  /sourcecode can be used as an alias for this command.</td> </tr>

<tr> <td>__XBOX_MIN_VGPR_COUNT </td> <td>If > 0, artificially sets the minimum number of VGPRs that must be used and also limits the max number of VGPRs that are available.</td> </tr>

<tr> <td>__XBOX_MAX_VGPR_COUNT</td> <td>If > 0, artificially limit the number of VGPRs that are available</td> </tr>

<tr> <td>__XBOX_FORCE_VGPR_COUNT </td> <td>If > 0, artificially sets the minimum number of VGPRs that must be used</td> </tr>

<tr> <td>__XBOX_ENABLE_FLOAT_V_TO_S </td> <td>Enable vector to scalar optimization on uniform float instructions which may save VGPRs at the cost of more SGPRs used or more instructions.</td> </tr>

<tr> <td>__XBOX_DISABLE_LICM</td> <td>Disable loop invariant code motion. LICM removes as much from the body of a loop as possible by hoisting into the block before the loop or by sinking to the block after the loop according to what can be done without changing the behavior safely</td> </tr>

<tr> <td>__XBOX_DISABLE_CSE</td> <td>Disable common subexpression elimination which attempts to identify short sequences of code that can be expected to produce the same result and replaces the duplicate sequences with the already-available value</td> </tr>

<tr> <td>__XBOX_ENABLE_STRUCTURIZE_RETURNS</td> <td>Enable coercing of a function of multiple returns into one with only one return on the front end. This avoids the necessity of cloning instructions to reconstruct control flow structure on the backend</td> </tr>

<tr> <td>__XBOX_DISABLE_GVN</td> <td>Disable global value number pass which examines and numbers values at a global scope to identify those that are redundant and replaces them with stored values to eliminate unneeded instructions.</td> </tr>

<tr> <td>__XBOX_ENABLE_REMAT</td> <td>Enables rematerializing, which will identify places where a stored value can be cheaply recalculated to save register space by cloning instruction instead of using the stored value. </td> </tr>

<tr> <td>__XBOX_SCHEDULER</td><td>
0 = Default.  Default is a balance between compile time and schedule result. It will try different strategies and find the best result. <br>
1 = MinReg.  Alternative strategy that attempts to minimize registure pressure. <br>
2 = Agressivly Scheduled.  This will enable a scheduling strategy which targets minimum register usage . Compilation time may be slow. <br>
3 = Disable.  This will skip instruction scheduling which reorders instructions to balance latency and register pressure. It helps in cases where the user wants to control the order of instruction themselves or for debugging.<br>
4 = ILP. Force the scheduler to choose "instruction level parallel" strategy which will favor memory latency hiding at the cost of register pressure. This can be combined with __XBOX_PARALLEL_MEM_READS to increase the number of grouped memory transactions.
</td></tr>

<tr> <td>__XBOX_PARALLEL_MEM_READS</td><td>Control the number of reads that the ILP scheduler will attempt to bunch up. This may greatly increase register pressure, but could heavily increase cache efficiency. Note that you do not have to force ILP through __XBOX_SCHEDULER, but it will only matter when the ILP scheduler is chosen as part of iterative scheduling (default strategy). Valid range: 0-31 (default value is 8) </td> </tr>

<tr> <td>__XBOX_TARGET_OCCUPANCY</td><td>
Hint to the compiler to optimize for a certain occupancy target. <br>
0 = Disable hint<br>
1-10 = valid range for Xbox One <br>
1-20 = valid range for Xbox Series X&#124;S <br>
</td></tr>

<tr> <td> __XBOX_ENABLE_AGGRESSIVE_REMAT</td><td>
Aggressively clone instructions for better occupancy. May cause a performance drop in case the compiler clones too much.
</td></tr>

<tr> <td>__XBOX_IGNORE_FLATTEN_ATTRIBUTE/td></td><td>
Do not flatten control flow even when [flatten] is used.
</td></tr>

<tr> <td>__XBOX_PER_THREAD_SCRATCH_SIZE_LIMIT_IN_BYTES</td><td>Set a limit on the amount of allowed scratch memory. Compilation fails if limit is exceeded.</td> </tr>

<tr> <td>__XBOX_FORCE_PS_ZORDER_EARLY_Z_THEN_LATE_Z</td><td>Force PS to request specific zorder mode from driver</td> </tr>

<tr> <td>__XBOX_FORCE_PS_ZORDER_EARLY_Z_THEN_RE_Z</td><td>Force PS to request specific zorder mode from driver</td> </tr>

<tr> <td>__XBOX_FORCE_PS_ZORDER_LATE_Z</td><td>Force PS to request specific zorder mode from driver</td> </tr>

<tr> <td>__XBOX_FORCE_PS_ZORDER_RE_Z</td><td>Force PS to request specific zorder mode from driver</td> </tr>

<tr> <td>__XBOX_PS_USE_RE_Z</td><td>Tell pixel shader to compile with RE_Z instead of LATE_Z</td> </tr>

<tr> <td>__XBOX_PRESERVE_ALL_INPUTS</td><td>This can be used to attempt to preserve all inputs to the shader. This can be used to force shaders to have the same input signature, thus avoiding provoking driver context rolls. Normally, the HLSL tool chain aggressively removes unused inputs.</td> </tr>

<tr> <td>__XBOX_MAX_PRESERVED_INPUTS</td><td>This can be used to attempt to preserve a user-specified number of inputs to the shader. This could reduce context rolls and improve perf by allowing the draw calls to fall into different preserved PS inputs groups. Normally, the HLSL tool chain aggressively removes unused inputs.<br><br>
Please note:<br>
1. The number of preserved inputs is counted by specifying the number of dxc input registers (Register column) in Input signature output by DXC compiler. (Compile with "/noprecompile" flag and check the first Input signature in output for choosing the desired number to preserve)<br>
2. For SV_* PS inputs, they will be counted but only SV_InstanceID, SV_RenderTargetArrayIndex, SV_ClipDistance, SV_CullDistance, SV_PrimitiveID will be preserved.<br>
3. Use the extra "/D__XBOX_PRINT_PS_INPUTS_PRESERVED_INFO=1" flag for more detailed PS inputs preserved information.</td> </tr>

<tr> <td>__XBOX_PRINT_PS_INPUTS_PRESERVED_INFO</td><td>This is a supplementary compiler flag to __XBOX_MAX_PRESERVED_INPUTS. It prints out the detailed PS inputs preserved information and helps diagnosis the problems in PS inputs preserve.</td> </tr>

<tr> <td>__XBOX_ENABLE_IEEE_MODE_REGS</td><td>Enables IEEE mode in the hardware at the cost of some perforamnce.  Floating point opcodes that support exception flag gathering quiet and propagate signaling NaN inputs per IEEE 754-2008. Min_dx10 and max_dx10
become IEEE 754-2008 compliant due to signaling NaN propagation and quieting. <br>
0 = Disable (default for all stages)<br>
1 = Enable </td> </tr>

<tr> <td>__XBOX_ENABLE_SPILL_TO_LDS</td> <td>Enable spill of VGPR to LDS.  Use __XBOX_MAX_VGPR_COUNT to limit VGPR usage and force a spill to improve occupancy.  This feature is experimental.  
The default is 0 (Disabled) </td> </tr>

<tr> <td>__XBOX_DISABLE_BLOCK_ALIGN</td> <td> Disable block alignment. Prevent insertion of s_nop to align code offsets for branch targets.  The default is 0 (block alignment enabled)</td> </tr>
  
<tr> <td>__XBOX_ENABLE_HOIST_DISCARD </td><td> Enable optimization to hoist discard early in the shader. Tries to hoist discard as early as possible in the shader.  The default is 1 (Enabled) </td> </tr>

<tr> <td>__XBOX_ENABLE_AGGRESSIVE_RA_SPLIT </td><td> Enable aggressive register allocation which split live interval when out of target occupancy.  The default is 0 (Disabled) </td> </tr>

<tr> <td>__XBOX_ENABLE_NONUNIFORM_RESOURCE_GLOBAL_LOAD </td><td> When accessing nonuniform cbuffer/byteaddress buffer/structured buffers, the compiler will use global_load with nonuniform offset to avoid generating a loop for nonuniform resource.  The default is 0 (Disabled) </td> </tr>

<tr> <td>__XBOX_DISABLE_UAV_WRITE_TO_UNALLOCATED_CHANNELS </td><td> By default, all channels to a UAV are written to, regardless of whether they are written explicitly in code or not.  This define disables the behavior and only channels that are written to explicitly in HLSL will be written to.  While this is not compliant with the HLSL standard, some performance may be gained by using this option.  The default is 0 (UAV writes are done to all channels) </td> </tr>

<tr> <td>__XBOX_DISABLE_SHADER_OBJECT_COMPRESSION  </td><td> By default, precompiled shader objects are compressed before embedding them in the output dxil blob. This define will cause the compiler to embed the uncompressed shader object. It can be used to enable better use of custom compression schemes of dxil blobs.</td> </tr>

<tr> <td>__XBOX_REQUIRED_THREADGROUP_SIZE  </td><td> Fail compilation if threadgroup x*y*z is not the specified number.<br><br>
Library authors can use this define as a means to enforce certain threadgroup size. For example, if `__XBOX_REQUIRED_THREADGROUP_SIZE=32`, and the shader has the following attribute `[numthreads(4,4,4)]`, the compiltion would fail, since 4*4*4 == 64 != 32.
</td> </tr>

 </table>


 
<a id="ID4EWPA5"></a>


##  Miscellaneous shader options on Xbox Series X&#124;S

The following miscellaneous defines are available on Xbox Series X&#124;S.


<table>
<tr> <th>

Define</th> <th>

Description</th> </tr>

<tr> <td>__XBOX_ENABLE_WAVE32 </td> <td>Enable wave 32 mode (wave 64 is always the default). Setting this to 0 forces wave64.</td> </tr>

<tr> <td>__XBOX_DISABLE_SUBVECTOR </td> <td>Disable automatic subvector insert.  Automatic subvector insert switches dynamically in a high vgpr pressure 
region to make use of shared vgprs in a 64 wave shader</td> </tr>

<tr> <td>__XBOX_SV_POS_ZW_VIA_ATTRIBUTE </td>
  <td>
  This define should be used on the VS and the PS at the same time. This define
  duplicates the .zw of the VS position output into an attribute output and
  imports it into the PS via that attribute instead of using the hardware
  supplied Z and W components of SV_Position. This enables the title to use
  SV_Position inputs into the Pixel Shader and still keep VRS working (VRS
  automatically turns off if the hardware SV_Positions.zw PS inputs are used).
  The hidden position zw values will be packed with other attributes. Because of
  this packing it is only safe to use this define when the VS and PS signatures
  match exactly. If the signatures do not match (for example the PS does not
  import all VS exports) then you must use the
  `__XBOX_SV_POS_ZW_VIA_UNPACKED_ATTRIBUTE` define instead to ensure correct
  results.

  This define must be placed on the shader that directly precedes the PS in the
  gpu pipeline. See [above](#types-of-shaders-in-direct3d-on-xbox) for details
  on the gpu pipeline stages.

  This define is only supported on the <a href="#VSPS">Direct3D VS and PS
  only</a> (VS->PS) or <a href="#VSHSDSPS">Direct3D Tessellation</a>. For the
  tessellation pipeline the define should be placed on the DS and PS since the DS
  will be compiled into the hardware VS stage.  It is not supported in the NGG
  pipeline or any pipeline with geometry shaders.
  </td>
</tr>

<tr> <td>__XBOX_SV_POS_ZW_VIA_UNPACKED_ATTRIBUTE </td>
  <td>
  This define is the same as `__XBOX_SV_POS_ZW_VIA_ATTRIBUTE` except the
  position export will not be packed with other attributes. This means the
  define can be safely used when the VS and PS signatures do not exactly match.
  If the signatures do match you should use the `__XBOX_SV_POS_ZW_VIA_ATTRIBUTE`
  define to allow packing and minimize attribute space.

  This define has the same pipeline restrictions as described in the documentation
  for the `__XBOX_SV_POS_ZW_VIA_ATTRIBUTE` define.
  </td>
</tr>

<tr> <td>__XBOX_ENABLE_SIGNATURE_PACKING</td> <td>Aggressively pack input and output shader signatures to minimize LDS usage and registers used.  The default 0 (disabled)<br> </td> </tr>

<tr> <td>__XBOX_ENABLE_16BIT_BUFFER_ACCESS_COALESCING</td> <td>This optimization combines contiguous 16-bit component load/store in a structured-buffer or byte-address-buffer in cases where the buffer access is dword aligned.  The default 0 (disabled)<br> </td> </tr>

<tr> <td>__XBOX_ENABLE_SCHEDULER_CLAUSING</td> <td> Enables the use of the 's_clause' instruction to request that the instruction arbiter does not break a chain of instructions. Only memory instructions are currently supported. <br> This functionality was implicit for Xbox One where adjacent memory instructions would be issued together (also called a soft clause). Xbox Series add an instruction (s_clause) to enforce that behavior. Without the instruction, the arbiter is free to swap waves on a SIMD, which can cause cache thrashing if a following memory instruction would hit in the cache, but can't because it's delayed due to another wave executing. <br> Enabling this define can affect the occupancy of the shader due to attempting to keep memory instructions together. The additional performance uplift due to increased cache efficiency should offset this cost. <br> Note: this define is experimental for now, and may cause corruption in certain cases. This will be fixed in the next GDK and this define may be enabled by default. <br> </td> </tr>

<tr> <td> __XBOX_DISABLE_WAITCNT_FOR_ORDERED_COUNT </td> <td> Suppress the automatic generation of "s_waitcnt" for every __XB_GdsOrderedCount intrinsic. This automatic generation is done by default to prevent hardware hangs, especially in the presence of multiple intrinsics within a single shader. Setting this define while using multiple intrinsics is still allowed, but note that a GroupMemoryBarrer() (or AllMemoryBarrier()) is required between each intrinsic as the hardware must execute the instructions in order. </td> </tr>

<tr> <td> __XBOX_ENABLE_AUTOVEC </td>
  <td>
  Enable the auto-vectorization optimization for 16-bit types. This optimization
  is enabled by default. It can be disabled by setting the value to 0
  (`/D__XBOX_ENABLE_AUTOVEC=0`).

  The auto-vectorizer combines independent 16-bit operations into a single
  packed-math instruction that can perform two 16-bit operations in one
  instruction (e.g. combine two `v_add_f16` into a single `v_pk_add_f16`). This
  optimization improves VALU utilization by reducing the number of instructions
  needed to perform a computation. It may also help to reduce VGPR usage in some
  cases.
  </td>
</tr>

<tr> <td> __XBOX_ENABLE_UNUSED_PARAMETER_REMOVAL</td>
  <td>
  Generate a table of offsets for the locations of "exp paramN" instructions in a
  vertex shader. This information will be used at PSO creation when a vertex shader
  is attached to a pixel shader to determine what attributes are live. There is a
  separate PSO flag (D3D12XBOX_PIPELINE_STATE_FLAG_DELETE_UNUSED_PARAMS) that is
  also required to perform this optimization.

  Note that the only supported pipeline is a VS-PS. This define may be enabled on
  other shader stages, but the optimization will not affect other pipeline types.
  </td>
</tr>

 </table>






## See also

[Shader Compiler](./shader-compiler.md)

