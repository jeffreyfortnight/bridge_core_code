---
title: "Getting the most from the Xbox shader compiler"
description: "Overview of the Xbox shader compilers, their purposes, and the benefits of various shader features."
ms.topic: overview
ms.date: 10/09/2024
permissioned-type: private 
---

# Getting the most from the Xbox shader compiler

> [!NOTE]
> This article is based on the ["Getting the most out of the Xbox shader compiler"](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/getting-the-most-of-out-the-xbox-shader-compiler/) presentation given at Xbox Dev Days 2024. This information was current as of May 2024. Several features might have changed or been updated since then.

This article describes the Xbox shader compiler, its components, and the importance of precompilation and recompilation in the development process. When we refer to the shader compiler, we generally mean the Xbox Series X|S version.

## Shader compiler overview

The *DirectX Shader Compiler* (DXC) tool translates high-level shader language (HLSL) shader code into a format that the GPU can understand and execute efficiently. This tool is included in the Microsoft Game Development Kit (GDK). The shader compiler is designed to work with different Microsoft platforms like Xbox One, Xbox Series X|S, and Windows PCs. There are different compilers and shader binaries for each platform. There are also key differences in how the shader compiler is used and optimized for each platform.

* Target hardware: DXC for Xbox is optimized for the specific hardware architecture of Xbox consoles and the custom GPUs in those consoles. The Windows version targets a wide range of PC configurations. This includes high-end gaming graphics cards.

* Shader Models: Xbox consoles use specific versions of DirectX shader models that are tailored to the hardware capabilities of the consoles. Windows PCs, however, must support a broader range of DirectX versions and shader models. This gives you more flexibility and higher performance on advanced hardware. 

* Performance optimization: Because Xbox consoles have fixed hardware specifications, the Xbox shader compiler is more finely tuned for performance optimization. Windows PCs, with their diverse hardware, require more generalized optimizations to ensure compatibility and performance across different systems.

* API support: While both platforms use DirectX, there are differences in how APIs and features are supported or implemented on Xbox compared to Windows. 

### Shader compiler stages

The shader compiler has two main stages: the *front end* and the *back end*.

The first main stage is the *front end*. During this stage, the *dxcompiler.dll* file compiles your HLSL code into [DirectX Intermediate Language](https://github.com/microsoft/DirectXShaderCompiler/blob/main/docs/DXIL.rst) (DXIL). DXIL is GPU-independent and supports either PCs or consoles. 

The PC version of the front end is available on [GitHub](https://github.com/Microsoft/DirectXShaderCompiler). Use this version to create your own *dxcompiler.dll* file. However, the GitHub front end doesn't support *precompilation* for Xbox. If you use DXIL on Xbox, you'll get a runtime compile step. Additionally, the GitHub front end doesn't support Xbox features. To get them, you'll need the shader compiler front end from the GDK.

The second main stage is the *back end*. It compiles from DXIL to the Instruction Set Architecture (ISA) of the GPU where the shader runs. On PCs, the back end is provided by the GPU vendor. On Xbox, the back end exists on both the console and the host PC. 

The Xbox Series X|S backend is named *newbe_xs.dll*, for *new back end*. It compiles from DXIL to [AMD RDNA2 ISA](https://www.amd.com/content/dam/amd/en/documents/radeon-tech-docs/instruction-set-architectures/rdna2-shader-instruction-set-architecture.pdf). On desktops, this is included in the AMD graphics driver.

The Xbox back end supports Xbox shader features and offline precompilations. You'll see an error message if you get a recompilation on Xbox.

### Xbox shader locations

The following six figures show where shader compilers are located.

**Figure 1.  Offline shader compiler.exe files.**

![Offline shader compiler exes](xdd24-gr02-s06x.png)

Figure 1 shows all the copies of *dxc.exe* (the shader compiler .exe file) beneath the GDK folder. Separate *dxc.exe* files are available for Xbox One (in the *XboxOne* folder) and Xbox Series X|S (in the *Scarlett* folder). There are separate shader compilers for each GDK installation.

**Figure 2.  Offline shader compiler .dll files.** 

![Offline shader compiler .dll files](xdd24-gr02-s09x.png)

Figure 2 shows the results of a search for *dxcompiler*.*dll*, the .dll version of the shader compiler. You'll see different versions of the .dll for Xbox One and Xbox Series X|S. *_x* denotes the Xbox One version. *_xs* denotes the Xbox Series X|S version. In addition, each GDK installation has two .dll files.

> [!NOTE]
> Historically, *xs* (no underscore) stands for Xbox Scarlett, not Xbox Series X|S.

**Figure 3.  Symbols path for shader compiler .dll files.** 

![Symbols path shader compiler .dll files](xdd24-gr02-s10x.png)

Figure 3 shows the shader compiler .dll files in each of the *symbols* folders in the GDK. These files are used by Visual Studio when a crash happens on the console and it generates a minidump. Minidumps require the shader program database (PDB) .pdb files and the binary. On a PC, this isn't an issue because the binary is on the same crashed PC. However, for a console crash, the binary is on the console. You'll need another copy of the binary to analyze the crash.

**Figure 4.  PIX shader compiler .dll files.** 

![PIX shader compiler .dll files](xdd24-gr02-s12x.png)

PIX also has a DLL version of the shader compilers for each platform and one for Xbox One backward compatibility on Xbox Series X|S. Figure 4 shows shader compiler .dll files in the *pixsc* (PIX shader compiler) folder. PIX uses these compilers for features such as Edit and Continue which require recompiling the shader.

**Figure 5.  Game OS virtual drive.**

![Game OS virtual drive](xdd24-gr02-s13x.png)

Figure 5 shows the *GameOs.xvd* file (game operating system, Xbox virtual drive) in the *sideload* folder of the GDK. Each of these files contains a copy of the entire console OS, including shader compilers. This file is used to manage the Game OS on an Xbox console and is deployed to Xbox with the game. 

You can use `xbdir` to see the contents of *GameOs.xvd* while a game is running. 

**Figure 6.  Inside the GameOS.vxd.**

![Inside GameOS.vxd](xdd24-gr02-s15x.png)

Figure 6 shows that the shader compiler .dll files exist on the console too, one for each platform and one for each copy of *GameOs.xvd*. You could compile HLSL at runtime. However, we don't recommend it. 

In the March 2023 GDK, when you use the matching compiler version, we recommended that you overwrite the PIX compiler .dll files manually with the required compiler version. A dialog box appears so you can select the folder where the compiler is installed. The shader compiler is automatically cached from each installed version of the GDK.

## Precompilation and recompilation

*Precompilation* is the process of compiling shaders offline before the game or app is run. The shaders are compiled during the development phase. The compiled shader code is included in the final build of the game. Precompilation has several advantages, including faster load times and reduced runtime overhead. Because the shaders are already compiled, the game doesn't need to compile them when it runs. This leads to smoother and more responsive gameplay. 

*Recompilation* is the process of compiling shaders that occurs at runtime while the game or app is running. This process is typically triggered when there are changes or updates to the shaders that weren't precompiled. Recompilation can add significant performance overhead because the game needs to pause and compile the shaders while it's running. This can lead to noticeable delays and a less smooth gaming experience. Recompilation is often used as an alternative when precompiled shaders aren't available or when there are compatibility issues.

We recommend that you use precompilation and avoid recompilation.

### Runtime recompilation

Runtime recompilation can cause issues that adversely impact performance. 

* Precompilation status unknown
* Precompilation disabled 
* Root signature mismatch
* No precompiled shader available 

We recommend that you manage the shader compilation process carefully to prevent these issues and help ensure smooth game performance.

The following list shows common runtime shader compilation warnings you might get on Xbox Series X|S. They appear when precompilation fails. Although this list isn’t comprehensive, these messages are some of the most important ones.

| **Shader compilation warnings**| 
| ---------- | 
| No warning <*StageName*> |
| Runtime Recompilation Required <*StageName*> - Precompilation status unknown |
| Runtime Recompilation Required <*StageName*> - Precompilation disabled |
| Runtime Recompilation Required <*StageName*> - Root signature mismatch |
| Runtime Recompilation Required <*StageName*> - No precompiled shader available |
| Runtime Recompilation Required <*StageName*> - Failed to deserialize precompiled shader |
| Runtime Recompilation Required <*StageName*> - Precompiled shaders found but requested HwStage not present |
| Runtime Recompilation Required <*StageName*> - Multiple matching precompiled shaders found |
| Runtime Recompilation Required <*StageName*> - Streamout mismatch |
| Runtime Recompilation Required <*StageName*> - Compiler option mismatch |
| Unknown warning <*StageName*> |

If you get a message that a precompiled shader isn't available, it might indicate that you've done one of the following:

* Used the PC version of *dxc.exe*
* Used the `-noprecompile` argument
* Set the `-D__XBOX_DISABLE_PRECOMPILE` flag

Another common error message is *root signature mismatch*. This can occur when the root signature in HLSL is different from the root signature in C++. This error also occurs when a root signature in one shader stage is different from the one in another shader stage. When there's a mismatch, the driver selects one root signature and recompiles the shader stages that don't align with it.

> [!TIP]
> If a shader binary was compiled with a root signature, you can call `CreateRootSignature` to retrieve it. You don’t need to declare the same root signature again in C++.

If you see the message, "Precompiled shaders found but requested HwStage not present" it might indicate that you've compiled the shader for the wrong hardware stage. The DirectX vertex shader (VS) and domain shader (DS) might need to be compiled in different ways, depending on what other shader stages are bound to the pipeline.

### Recompilation in GDK samples

The Advanced Technology Group (ATG) at Microsoft recently updated some instances of runtime recompilation in the GDK samples. The following are examples of recompilation operations that were updated.

#### Example 1: Precompiled shaders found, but the requested HwStage isn't present

``` cpp
// This VS will be followed by GS rather than a PS. 

VSNull main()
{
    return (VSNull)0;
}
```

According to the comment, a geometry shader (GS) is bound in this example. When you compile the shader, there aren't any errors. However, when you call `CreateGraphicsPipelineState` later, you get the following error.

XBSC W1005: Runtime Recompilation Required (DxStage=VERTEX, HwStage=ES) - Precompiled shaders found but requested HwStage not present

To fix this issue, add the following shader compiler directives.

```cpp
#ifdef __XBOX_SCARLETT
#define __XBOX_PRECOMPILE_VS_GS 1
#define __XBOX_PRECOMPILE_VS_PS 0
#endif
```

`VS_GS` means that the shader is a VS and that a GS will follow it. The first `#define` fixes the runtime recompile. The second `#define` skips the default compile of `VS_PS` because it won't use that combination. 

#### Example 2: Root signature mismatch

The second example results in a root signature mismatch warning.

```cpp

static auto vertexShaderBlob = DX::ReadData(L"VertexShader.cso");
static auto pixelShaderBlob = DX::ReadData(L"PixelShader.cso");
static auto fullScreenPSBlob = DX::ReadData(L"FullScreenQuadPS.cso");
static auto fullScreenVSBlob = DX::ReadData(L"FullScreenQuadVS.cso");
...
D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
    psoDesc.pRootSignature = m_fullScreenQuad->GetRootSignature();
    psoDesc.VS = { vertexShaderBlob.data(), vertexShaderBlob.size() };
    psoDesc.PS = { fullScreenPSBlob.data(), fullScreenPSBlob.size() };
…
DX::ThrowIfFailed(device->CreateGraphicsPipelineState(&psoDesc, 
    IID_GRAPHICS_PPV_ARGS(m_renderHDRImagePSO.ReleaseAndGetAddressOf())));

```

In this example, the VS and PS passed to `CreateGraphicsPipelineState` have mismatched names. The VS is called `VertexShader.cso`, but the PS is called `FullScreenQuadPS.cso`. The root signature is called `m_fullScreenQuad`. It matches the PS, but not the VS.
This example accidentally mixes two different root signatures in one pipeline state object (PSO).

The following warning appears when you call `CreateGraphicsPipelineStat`.

XBSC W1002: Runtime Recompilation Required (DxStage=VERTEX, HwStage=VS) - Root signature mismatch: Define __XBOX_STRIP_ROOT_SIGNATURE=0 for more diagnostics

To fix this issue, see which root signature is correct by finding which one matches the bindings you made. 

In this case, to avoid runtime compilation warnings, change the following line.

`psoDesc.VS = { vertexShaderBlob.data(), vertexShaderBlob.size() };` 

Make it full screen.

`psoDesc.VS = { fullScreenVSBlob.data(), fullScreenVSBlob.size() };`

### Recompilation costs

Recompilation is slow and can result in irregular frame dips or screen stutter during gameplay. Because you can precompile offline, console games shouldn't have screen stutter. 

Recompilation also costs memory. If you recompile even one shader, you must load the back end. Currently, this is 27 MB of code. If you use DirectX Raytracing (DXR), you also need to load the back end.

## HLSL language versions

When an HLSL *language version* is discussed, features are referred to that don't need underlying hardware capabilities, such as bitfields. Each new HLSL language version includes changes to the shader compiler front end, but not the back end.

### HLSL 2021

HLSL 2021 is the latest version of HLSL and has many advanced features. It was first available in the March 2022 GDK and became the default on Xbox in the October 2023 GDK. If you use the October 2023 GDK and see regressions in rendering or compilation errors, revert to an earlier version by using the `-HV 2018` argument and see if it eliminates the issues. We recommend that you upgrade to HLSL 2021. 

#### HLSL 2021 features

HLSL 2021 introduces several new features that align more closely with C++ functionality and syntax. These features include the following:

* Template functions and data types
* Member operator overloading for user-defined data types
* Bitfield members for data types
* Strict casting of user defined data types
* Logical operator short-circuiting for scalar types
* C++ `for` loop scoping rules

#### HLSL 2021 and DXR inline headers

The new templates feature is already used in the inline headers. The following example is the inline raytracing source code that provides support for inline any hit shaders and intersection shaders. This code is in the March 2024 GDK.

```cpp
#if XDXR_USE_HLSL_2021
template<uint TFlags = 0, typename TLambda = InlineNullLambda>
#else
typedef InlineNullLambda TLambda;
#endif
struct XboxRayQuery
{
…
}
```

Before HLSL 2021 there weren't any templates. You had to use `#defines`. Although you could specify options, they were global across the entire code base. HLSL 2021 now behaves like higher-level languages. You can now share more code between C++ and your shaders. Now, you can make multiple choices by using template arguments at different calling sites. These choices refer to the ability to specify different types or values for template parameters, allowing for more flexible and reusable code. 

For more information about DXR and HLSL 2021, see the [Xbox Dev Days 2024 presentations](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/) ["Xbox raytracing 2024 update"](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/xbox-raytracing-2024-update/) and ["Xbox raytracing performance and optimization"](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/xbox-raytracing-performance-and-optimization/).  

#### HLSL Migration Guide and updated GDK samples

The [HLSL 2021 Migration Guide](https://devblogs.microsoft.com/directx/hlsl-2021-migration-guide/) explains errors that you might get when porting to HLSL 2021. ATG recently upgraded the GDK samples by using the guide to work with HLSL 2021. Because the language version changed, ATG upgraded the samples so they would compile. 

The following examples show how to use the upgraded HLSL 2021 features.

#### Example 1: Ternary operator must be scalar

This example shows the shader compiler code that previously compiled without any errors when HLSL 2018 was used. 

```HLSL 2021

float3 MapHDRSceneToDisplayCapabilities(float3 normalizedLinearValue, …)
{
    float3 ST2084 = LinearToST2084(normalizedLinearValue);
…
    float3 mappedValue = (b0 * (1 - t)) + (b1 * t);         // Final lerp for Bezier
…
    return (ST2084 > softShoulderStart2084) ? mappedValue : ST2084;
}
```

This code now fails on the last line when HLSL 2021 is used. The following error appears.

error G5A95C174: condition for short-circuiting ternary operator must be scalar, for non-scalar types use 'select' return (ST2084 > softShoulderStart2084) ? mappedValue : ST2084; select((ST2084 > softShoulderStart2084), mappedValue, ST2084)

This error indicates that the `ternary ?:` operator must be used with scalars in HLSL 2021. In this example, the `float3` inputs and outputs are no longer supported. The error also provides a solution—using the new built-in `select` function. It didn't exist in HLSL 2018. To fix the compiler error, replace the broken line with the following:

`return select((ST2084 > softShoulderStart2084), mappedValue, ST2084);`

The shader no longer compiles by using HLSL 2018. To support both language versions, use the `_HLSL_VERSION` `#define`.

#### Example 2: Undeclared identifier

The following is an example of code that compiled successfully when HLSL 2018 is used but fails when HLSL 2021 is used.

```cpp
void main(uint ThreadId : SV_GroupThreadId)
{
    for (uint binIndex = ThreadId; binIndex < numBins; binIndex += NUM_THREADS)
    {
…
    }
    GroupMemoryBarrierWithGroupSync();

    for (binIndex = ThreadId; binIndex < numBins; binIndex += NUM_THREADS)
    {
…
    }
}
```

The compiler fails on the last line `[for (binIndex = ThreadId; binIndex < numBins; binIndex += NUM_THREADS)]`. The following error message appears.

error GD35A792B: cannot initialize return object of type 'Interpolants' with an lvalue of type 'Vertex' return In;

In this case, the `binIndex` variable is declared in the first loop and reused in the second loop. In HLSL 2018, the scope of `binIndex` is the scope that contains the loop. In HLSL 2021, the scope of binIndex ends with the first loop. 

To fix this issue, declare 'binIndex` again in the second loop. Replace the broken line with the following:

`for (uint binIndex = ThreadId; binIndex < numBins; binIndex += NUM_THREADS)`

This issue is a breaking change and won't compile in HLSL 2018.

#### Example 3: Can't initialize return object

In this example, the compiler fails on the last line. 

```cpp
struct Vertex
{
    float4 position     : SV_Position;
    float4 color        : COLOR0;
};
struct Interpolants
{
    float4 position     : SV_Position;
    float4 color        : COLOR0;
};
Interpolants main( Vertex In )
{
    return In;
}
```

The following error message appears.

error GD35A792B: cannot initialize return object of type 'Interpolants' with an lvalue of type 'Vertex'
    return In;

In this case, HLSL 2021 doesn't allow an implicit cast from `Vertex` to `Interpolants` even though they have identical declarations. To fix this issue, add an explicit cast by replacing the broken line with the following:

`return (Interpolants) In;`

### HLSL 202*x*

HLSL 202*x*, the next version of HLSL, is in the early design phase. The primary goals of this version is to make the HLSL language be more regular and more consistent with C++. In addition, language behaviors will be codified so that they’re easy to understand. As a secondary, long-term goal, this version will make language behaviors more regular so that a formal language specification can be produced. 

Proposed features for HLSL 202*x* are a combination of new features for the language to improve compatibility with C++ and the removal of old features that caused inconsistency. 

In the HLSL next-after-next version we will continue adding DXIL support to LLVM. 

## HLSL shader models

Unlike HLSL language versions, shader models bring features that require new hardware support. You can see the highest supported shader model by using `ID3D12Device::CheckFeatureSupport` with `D3D12_FEATURE_SHADER_MODEL`.

When the new Xbox Series consoles were released, they supported parts of Shader Model 6.0 through Shader Model 6.5. Support for lower shader models was discontinued. Since that time, Shader Models 6.6 through 6.8 were released. Not all features from these shader models are supported on Xbox Series X|S. Use [shader model version defines](https://github.com/microsoft/DirectXShaderCompiler/wiki/Predefined-Version-Macros#shader-model-version-defines) to see which shader model version is targeted by the compiler. 

**Figure 7.  Shader models in Microsoft Visual Studio 2022.**

![Shader models in Visual Studio 2022](xdd24-gr02-s52x.png)

Figure 7 shows where Visual Studio 2022 lists Shader Model 6.6 in the properties of the HLSL files. This indicates that this shader model is already available.

**Figure 8.  Shader models in the March 2024 GDK.**

![Shader models in March 2024 GDK](xdd24-gr02-s53x.png)

Figure 8 shows where the shader models are located in the March 2024 GDK.

You can manually specify Shader Model 6.7 in Visual Studio. Shader Model 6.8 is supported on the latest PC shader compiler. However, using Shader Model 6.8 in the Xbox GDK will cause an error.

To see the highest supported shader model version, use `ID3D12Device::CheckFeatureSupport` with `D3D12_FEATURE_SHADER_MODEL`.

### Shader Model 6.6

Shader Model 6.6 was publicly available as of April 2021. It includes the following features.

* New atomic operations (1)
* Dynamic resources (1)
* Helper lane detection (1)
* Compute derivatives
* Pack and unpack intrinsics
* WaveSize (2)
* Raytracing payload access qualifiers

(1) Already supported on Xbox 
(2) Partial equivalent on Xbox

*Dynamic resources*, often called *bindless resources*, enables a shader to reference any descriptor in the bound descriptor heaps. This feature requires an explicit binding through the root signature. Xbox Series X|S and Xbox One support Dynamics resources.

For more information about Shader Model 6.6, see the [developer blog entry for Shader Model 6.6](https://devblogs.microsoft.com/directx/hlsl-shader-model-6-6/).

### Shader Model 6.7 

Shader Model 6.7 was introduced in July 2022. Its new features are all advanced texture operations that include the following:

* Integer sampling
* Raw gather
* Casting resources to unsigned integer views
* Raw gather built-in shader function
* Programmable offsets
* Explicit sample compare level
* Writable multisampled textures
* QuadAny/QuadAll
* Helper lanes in Wave Ops mode

For more information about Shader Model 6.7, see the  [developer blog entry for Shader Model 6.7](https://devblogs.microsoft.com/directx/shader-model-6-7/). 

### Shader Model 6.8

Shader model 6.8 was introduced in March 2024 and includes the following features.

* Work graphs
* Expanded comparison sampling
* Extended command information**
* Wave size range

** Partial equivalent on Xbox

The feature most relevant to Xbox is *Extended command information*. It's the new system value semantics `SV_StartVertexLocation` / `SV_StartInstanceLocation`. These semantics are on Xbox with slightly different names.  On Xbox, `SV_StartVertexLocation` is referred to as `__XB_BaseVertexLocation()`. `SV_StartInstanceLocation` is referred to as `__XB_StartInstanceLocation()`. For more information see [Extended Command Information](https://microsoft.github.io/hlsl-specs/proposals/0015-extended-command-info.html).

## Useful HLSL Xbox shader compiler directives

HLSL Xbox shader compiler directives, particularly the `#define` statements, offer control over precompilation, advanced resource management, and enhanced debugging and profiling. These capabilities fine-tune your shaders for optimal performance on the Xbox platform.

For more information about Xbox shader compiler directives, see [Using defines on Xbox](../tools\tools-console\shadercompiler/dxc-xbox-defines.md). 

For more information about compiler intrinsics, see [DXC compiler intrinsics](../tools\tools-console\shadercompiler/dxc-xbox-intrinsics.md) 

### HLSL Xbox shader compiler directives

| **Xbox shader compiler directive** | **Description** | 
| ---------- | ---------- |
| `-D__XBOX_ENABLE_WAVE32=1` | Compiles for wave32 instead of wave64. |
| `-D__XBOX_XIC_ENABLE=1` | Compiles with options that optimize occupancy. | 
| `-D__XBOX_PER_THREAD_SCRATCH_SIZE_LIMIT_IN_BYTES=0` | Prevents the use of scratch memory, eliminating the need for runtime allocation. |
| `-D__XBOX_ENABLE_SPILL_TO_LDS=1` | Spills to local data storage (LDS)
| `-D__XBOX_PRECOMPILE_NGG=1` | Compiles the VS as Next Generation Geometry from AMD, which culls triangles in shader code. |
| `-D__XBOX_DX12_ROOT_SIGNATURE=<root-signature-string>` | Specify the root signature in the command line argument. You can also use `-rootsig-define`. |
| `-D__XBOX_SV_POS_ZW_VIA_ATTRIBUTE=1` | Pass `SV_Position.zw` through an interpolant. Required for variable rate shading (VRS). |
| `-D__XBOX_ENABLE_SIGNATURE_PACKING=1` | Pack two `float16_t4` parameters into each `float4` parameter. |

For more information about Xbox directives, see the [Xbox Dev Days 2024 presentations](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/) ["Mesh Shaders: tales from the trenches"](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/mesh-shaders-tales-from-the-trenches/) and ["GPU performance tips and tricks"](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/gpu-performance-tips-and-tricks/). 

## Shader program database files

Many GPU capture features rely on shader .pdb files and their symbols. A partial list of these features includes the following:

* View HLSL
* View disassembly with inline HLSL
* Automatically populate buffer layouts
* Edit and continue
* Change compile arguments
* HLSL debugging 

### Shader .pdb files in PIX GPU captures 

With .pdb files, you can view shaders as HLSL in PIX GPU captures.

**Figure 9.  HLSL shader code in a PIX GPU capture.**

![HLSL shader code in a PIX GPU capture](xdd24-gr02-s64x.png)

Figure 9 shows HLSL shader code outlined in purple in a PIX GPU capture. You can modify the HLSL by using the Edit and Continue feature.

In PIX, you can also view shader disassembly with inline HLSL.

**Figure 10.  Shader disassembly with inline HLSL.**

![Shader disassembly with inline HLSL](xdd24-gr02-s65x.png)

Figure 10 shows the *// [src]* links that navigate from the GPU instructions to the HLSL code that generated them.

**Figure 11.  Editing arguments in PIX.**

![Editing arguments in PIX](xdd24-gr02-s66x.png)

Figure 11 shows how to edit a `wave32` argument (outlined in purple) within a PIX capture.

You can view shader compiler arguments and use the Edit and Continue feature to edit them. This is an effective way to try out the shader compiler directives mentioned earlier.


**Figure 12.  HLSL shader debugger.**

![HLSL shader debugger](xdd24-gr02-s67x.png)

Figure 12 shows the HLSL shader debugger in PIX.

You can use .pdb files and use the HLSL shader debugger to step forward and backward through code, and monitor variables.

### Shader .pdb files in High-Performance Interactive eXecution dumps

Shader .pdb files in High-Performance Interactive eXecution (HIX) captures of GPU dumps provide detailed debugging information that maps compiled shader code back to the original HLSL source code. 

**Figure 13. A GPU hang in HLSL code.**

![GPU hang in HLSL code](xdd24-gr02-s69x.png)

Figure 13 shows an example of a GPU hang outlined in purple. If there were more waves, a heat map of the wave locations would appear.

**Figure 14. A GPU hang in mixed-mode disassembly.**

![GPU hang in mixed mode disassembly](xdd24-gr02-s70x.png)

Figure 14 shows a GPU hang in mixed-mode disassembly and the location of the hung wave.

### Shader .pdb files outside captures

Shader .pdb files are useful in contexts outside PIX captures; for example, during live debugging sessions.  

**Figure 15. Live debugging session.**

![Live debugging session](xdd24-gr02-s72x.png)

Figure 15 shows a live debugging session with HLSL source code, variable watches, and breakpoints outlined in purple. This shader is identical to the previous hang, but the live break-in occurs before the hang was detected. The title is paused and will resume after debugging.

**Figure 16. Shader Explorer tool.**

![Shader Explorer tool](xdd24-gr02-s73x.png)

Shader .pdb files support the new Shader Explorer tool that helps you optimize individual shaders. Figure 16 shows that the Shader Explorer opened after the hang dump in Figure 14. 

### Embedding .pdb files in PIX captures

PIX resolves .pdb files when captures are taken or opened. The **Shader Symbols** view lists the results. On Xbox, after the .pdb files are resolved and the capture is saved, the .pdb files are embedded in the capture.

**Figure 17.  Two unresolved .pdb files in PIX.**

![Two unresolved .pdb files](xdd24-gr02-s75x.png)

Figure 17 shows two unresolved .pdb files in PIX. The **Shader Symbols** view in PIX shows you which .pdb files have been found. In this example, two .pdb files are missing ("Failed to load the PDB file"),  while others are present ("Symbols loaded"). You can use this view to set up .pdb file search paths.

### Obtaining shader .pdb files

The Xbox shader compiler, integrated into the GDK, provides the tools and options to generate .pdb files with the required debugging information. The following table describes these flags and options.

| **Flag/option** | **Description** |
| ---------- | ---------- | 
| `-Zi`   | This option enables debugging information and generates a full .pdb file. This option can't be used with `–Zs`. |
| `-Zs`   | This option generates a slim PDB with just sources and compilation options. This option can't be used with the `-Zi` option. |
| `-Qembed_debug`| This flag embeds the debugging block in the shader. This flag must be used with the `-Zi` option.|
| `-Qstrip_debug`| This option removes debugging information from shader bytecode. This option must be used with the `/Fo \<file>` option. It specifies the output file for the compiled shader.|
| `-Fd \<file>`| By default, this flag strips the debugging block. |
| `-Zsb`| This option is based on the shader binary and is used in shader compilation to calculate the hash of a shader object. |
| `-Zss`| This option is based on HLSL, compiler options, and the compiler version. This option also calculates the hash of a shader object.|

#### Full .pdb files vs. Slim .pdb files 

Full .pdb files use the `-Zi` option and are ready to use. However, they're large and slow to generate. They contain comprehensive debug information that isn't always necessary for every situation. Full .pdb files, even after being stripped, remain cumbersome to handle. 

Slim .pdb files are generated with the `-Zs` option. They're smaller and generate more quickly because they don't contain native debugging information. They're basically a copy of the HLSL and command arguments.  Slim .pdb files are supported on Xbox consoles and PCs. 

We recommend the slim .pdb files option when compared to using full .pdb files. PDBs are usually used on only a few shaders because generating full debugging information for every shader is unnecessary. However, because slim .pdb files don't contain native debugging information, some shaders require a full PDB. In that scenario, you should select **Generate Full PDB** in PIX.

#### Embed or strip debugging information

The `-Qembed_debug` option in the shader compiler is used to embed debugging information into the compiled shader binary. This option is useful for debugging because it provides access to detailed information about the shader's execution without separate debugging files. This option is convenient but has a memory cost. `-Qembed_debug` is used in combination with the `-Zi` flag. 

The `-Qstrip_debug` option strips debugging information from the compiled shader binary. The shader typically doesn't contain debugging information like variable names, line numbers, and other metadata. This reduces the size of the shader and potentially improves how it performs. This option is used with the `/Fo \<file>` flag.

The `-Fd \<file>` argument specifies the name of the .pdb file you generate during the compilation process. You can choose an explicit file name or let the shader compiler autogenerate one by using `-Fd.\`. Save your .pdb file with the autogenerated name so that PIX can locate it.

#### Shader hash 

A *shader hash* is a unique, 16-byte identifier that's generated during the shader compilation process. A shader hash is calculated in one of two ways: as a *binary hash* that's based on the shader binary or a *source hash* that's based on the input HLSL, compiler options, and compiler version.

The binary hash is the default option. It's created with the `-Zsb` argument. To create the source hash, use the `-Zss` argument.

> [!NOTE] 
> When two shaders are compiled and result in identical GPU instructions, they're treated as identical by the binary hash. Debugging one might inadvertently lead to debugging the wrong one. As a best practice, we recommend that you name your .pdb files with their shader hash. For more information about shader PDB best practices, see [Shader PDBs in PIX](../tools\tools-console\pix\gpu/pix-shader-pdbs.md).

The shader hash occurs in the following places. 

* Embedded in the binary as `DXC_PART_SHADER_HASH`
* Embedded in the .pdb file
* In an autogenerated name of the .pdb file by using the `-Fd` flag with a trailing backslash
* In the initial NOP instructions of the shader

**Figure 18.  A shader hash inside a binary.**

![A shader hash inside a binary](xdd24-gr02-s87x.png)

Figure 18 shows the shader hash inside the binary. The word "HASH" appears before the hash. 

**Figure 19.  Shader hash inside a .pdb file.**

![Shader hash inside a .pdb file](xdd24-gr02-s88x.png) 

Figure 19 shows the same hash inside a .pdb file for the shader. This is one way that PIX can determine that the .pdb file matches the shader.

If you know the name of the .pdb file that's associated with the binary, you can open it in a text editor and find the same 16 bytes. However, you might have to open every .pdb file to see if it contains the right hash. 

**Figure 20.  Shader hash with an autogenerated .pdb file name.**

![Shader hash with an autogenerated .pdb file name](xdd24-gr02-s89x.png)

Figure 20 shows the hash as an autogenerated .pdb name. It's easier to let the shader compiler use the `-Fd` argument with a trailing backslash to name the .pdb file for you. This is also an easier way for PIX to find the .pdb file because PIX can search for a file that has the same name as the hash. Otherwise, PIX needs to open every .pdb file in the symbol path and look inside for the hash.

**Figure 21.  A shader hash as an initial NOP instruction in the shader in PIX.**

![A shader hash as an initial NOP instruction in the shader in PIX](xdd24-gr02-s90x.png)

Figure 21 shows the shader hash as the initial NOP instruction in the shader in PIX. 

You can find the .pdb file even if you no longer have the full shader binary because the hash is embedded in the instructions. This can occur, for example, in retail hang dumps. Every shader on Xbox Series X|S begins with two NOP instructions that each contain 8 bytes of payload. You'll recognize these as the same 16 bytes that were in the previous examples.

**Figure 22.  How PIX finds .pdb file names from the shader hash.**

![How PIX finds PDB file from the shader hash](xdd24-gr02-s91x.png)

Figure 22 shows how PIX identifies the shader hash in various ways, and then uses it to locate the matching .pdb file.

### DXR and .pdb files

Using DXR with Xbox .pdb files is a process that involves several steps. They ensure that the GPU instructions are compiled correctly, and that the necessary debug information is generated. Following is a detailed explanation of the process.

#### Compile shader libraries

DXR shaders are first compiled as libraries. Because libraries aren't precompiled, runtime recompilation with DXR is unavoidable. Compile time is manageable because of the typically small number of DXR shaders in a game. 

Use the *dxc.exe* compiler with the `-Zi` flag to compile individual shader libraries such as hit shaders, miss shaders, and ray generation shaders.  For example, to compile a hit shader you would use the following command. 

`dxc.exe -Tlib_6_6 hitshader.hlsl -Zi'

The `-Tlib_6_6` flag specifies that the target is a library for Shader Model 6.6. The hitshader.hlsl file contains the HLSL file shader code.

 You can also use `-Fd` with `-Qembed_debug`. Use this combination to embed debug information directly into the executable file. Avoid using `-Qstrip_debug` or `-Fd`.

#### Embedded ILDB debug information

The compiled shader libraries contain embedded intermediate language debug (ILDB) information. It maps the HLSL code to DXIL instructions. It is crucial for generating the final debugging information when the shaders are linked together at runtime.

#### Link shader libraries

At runtime, the individual shader libraries are linked together by using the `CreateStateObject()` function. It compiles the GPU instructions and generates the full .pdb file that contains the complete debugging information. We recommend that you use full .pdb file option with DXR. 

#### Store the PDB file

The resulting .pdb file must be stored either on the development drive or in the Development Kit memory. We recommend that you store it in the devkit memory, which is the default setting. This can be done by setting the `SetCompileTimeShaderPdbPathX()` function to `nullptr`.

This option uses the 6 GB of additional *tooling* memory that's available for the Lockhart Profiling mode on the Xbox Series S devkit. This option isn't available in retail mode.

To store the .pdb file to the console drive, call the `SetCompileTimeShaderPdbPathX` API to specify the .pdb file creation path where the .pdb files will be dumped. For example, `SetCompileTimeShaderPdbPathX(L"<path>\\pdbs\\");`

#### Best practices

To ensure the embedded full ILDB .pdb files are included in the DXIL libraries for PIX on Xbox, compile your DXR shader libraries with the `-Zi` flag and without the `-Fd` flag. This allows the `CreateStateObject()` function to generate the full .pdb file on the console without any additional steps.

## Recommendations

We recommend that you do the following when you develop your game.

* Fix unexpected runtime shader recompilations.
* Move to `-HV 2021`.
* Try out Shader Model 6.6.
* Create PDBs with `-Zs` `-Fd` `my-shader-pdb-path\\`.
* Retain .pdb files for the shipping game to debug retail hangs.

## Contact us

If you encounter any issues with the Xbox shader compiler, please contact us by using the following links.

| **Team** | **Email** | 
| ---------- | ---------- |
| HLSL Team | AskHlsl@microsoft.com |
| PIX Team | xb1PixTeam@microsoft.com |
| HIX Team | HixSupport@microsoft.com |
| Xbox Developer Forums | https://forums.xboxlive.com/ |

Xbox Report-A-Problem

* Title bar button in PIX and Xbox Manager
* Extensions—Xbox in Visual Studio 2022 main menu

Learn more at [MicrosoftGameDev.com](http://www.microsoftgamedev.com/).

## Next steps

If you'd like to review the presentation materials related to this article, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* PowerPoint presentation: G02.EN_Xbox_Shader_Compiler.XboxDevDays2024.pptx in Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05) 
* Video presentation: G02US.EN_XboxShaderCompiler.XDD2024.mp4 in DevDays2024-enGraphicsTrackVideos-DD.EN.2024.05

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/software-download/gdk).

1. Under **Select file type**, select **Conference Materials**, and then select **Confirm**.

1. Under **Select build/version number**, choose the following graphics presentations.

   * Dev Days 2024 (en) Graphics Track Presentations (DD.EN.2024.05)

   * Dev Days 2024 (en) Graphics Track Video (DD.EN.2024.05)

   * Dev Days 2024 (ja) Graphics Track Presentations (DD.JA.2024.05)

1. Select **Download Now**, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and unzip (extract) the files from the compressed folder.

<a id="see-also"></a>

## See also

[Using DXC.exe and the dxcompiler .dll interface](../tools\tools-console\shadercompiler/dxc-usage.md)

[Shader PDBs in PIX](../tools\tools-console\pix\gpu/pix-shader-pdbs.md)

