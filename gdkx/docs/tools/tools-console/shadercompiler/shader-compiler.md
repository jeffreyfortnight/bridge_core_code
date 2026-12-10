---
author: aablackm
title: "Shader compiler overview"
description: "The DirectX Shader Compiler (DXCompiler or DXC) is a new shader compiler for Windows and Xbox."
kindex: Shader Compiler, Introduction
ms.author: mdougher
ms.topic: article
edited: 12/23/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Shader Compiler



The DirectX Shader Compiler (DXCompiler or DXC) is a new shader compiler for Windows and Xbox. 

DXC is already required for ray tracing and other new features on Windows. Moving forward, DXC will be the supported path to enable many other new features, including features available on future gaming platforms that are under active development. We'll be adding many more Xbox intrinsics, new shader model support, and many other features and performance improvements in future releases.

The older D3D Shader Compiler (D3DCompiler or FXC) is deprecated and no longer supported. 

## HLSL 2021

As of the October 2023 GDK, DXC defaults to the HLSL 2021 language.  HLSL 2021 adds support for various C++ style features:<br/>

* Template functions and structs
* Bitfields on struct elements
* Operator overloading
* C++ style function overloading
* Logical operation short-circuiting for scalars

For more details see [HLSL 2021](https://github.com/microsoft/DirectXShaderCompiler/wiki/HLSL-2021) and [HLSL 2021 Migration Guide](https://devblogs.microsoft.com/directx/hlsl-2021-migration-guide/).

To use the previous default language, HLSL 2018, pass `-HV 2018` to the compiler.

A list of current issues on github is under the [HLSL 2021 issue label](https://github.com/microsoft/DirectXShaderCompiler/issues?q=is:open+is:issue+label:hlsl2021).  

Feel free to file a bug on github or reach us at [AskHLSL@microsoft.com](mailto:AskHLSL@microsoft.com) with feedback and issues.  

## In development

DXC for Xbox is currently under active development. We'll be adding a new simplified compiler .dll interface, many more Xbox intrinsics, new shader model support, and many other features and performance improvements in future releases.

The team can be contacted at [AskHLSL@microsoft.com](mailto:AskHLSL@microsoft.com).

## Shader Compiler Help

* [Using DXC](./dxc-usage.md): How to use the compiler command line interface (dxc) and .dll interface (dxcompiler_x.dll)

* [FXC to DXC Port Guide](./dxc-port-from-fxc.md): A few tips and tricks when porting shaders to DXC

## Xbox-specific features

DXC for Xbox supports many special defines and intrinsics that aren't available on Windows. For more information, see the following:

* [Xbox defines](./dxc-xbox-defines.md)  

* [Xbox intrinsics](./dxc-xbox-intrinsics.md) 

* [Xbox HLSL Extensions](./dxc-xbox-extensions.md) 

* [Xbox Supported Shader Model Features](#shader-model-support)

### Precompilation

On Xbox the DXC compiler can compile HLSL all the way down to the final
Instruction Set Architecture (ISA) instructions for the Xbox GPUs. This allows
for titles to avoid an expensive runtime compile step that goes from DXIL to ISA
instructions. We call this full compile step "precompilation" because it compiles
the shaders to ISA offline (on the development PC) instead of online (on the
Xbox console).

There are [various defines](dxc-xbox-defines.md#ID4E3JAC) available that control
precompilation.  On xbox there are basically 3 ways to compile the shaders.

A. Offline precompile stripped dxil (/D__XBOX_STRIP_DXIL=1)

```
+--------------+
| DXC (offline)|
+--------------+

HLSL -> DXIL  -> ISA
  |           |
  |           +
  +------> RootSig

+---------------+
| XBOX (runtime)|
+---------------+

ISA  -> Use ISA if valid, otherwise error
     ^
     |
     +
  RootSig
```

B. Offline precompile unstripped dxil (/D__XBOX_STRIP_DXIL=0)

```
+--------------+
| DXC (offline)|
+--------------+

HLSL ->  DXIL -> DXIL+ISA
  |           |
  |           +
  +------> RootSig

+---------------+
| XBOX (runtime)|
+---------------+

DXIL+ISA -> Use ISA if valid, otherwise recompile from DXIL
         |
         +
       RootSig
```

C. Offline no-precompile (/D__XBOX_DISABLE_PRECOMPILE)

```
+--------------+
| DXC (offline)|
+--------------+

HLSL -> DXIL

+---------------+
| XBOX (runtime)|
+---------------+

DXIL  -> compile to ISA
      |
      +
    RootSig
```
   

On PC you only have option C, but on Xbox we prefer option A because there is no runtime overhead. PC shader compilers are optimized to run in Just In Time (JIT) mode so they can quickly compile DXIL -> ISA. On Xbox we have a more heavyweight compiler because we expect to run offline the majority of time and can spend longer to optimize the code.


## External documentation

You can see the full source and even contribute to the new front end compiler on GitHub:
    [DirectXShaderCompiler](https://github.com/Microsoft/DirectXShaderCompiler).

General documentation on high-level shader language (HLSL) can be found on Microsoft Docs:
    [Reference for HLSL](/windows/desktop/direct3dhlsl/dx-graphics-hlsl-reference).

Documentation on the new compiler and the more advanced shader models are now on GitHub:
    [DirectXShaderCompiler wiki](https://github.com/Microsoft/DirectXShaderCompiler/wiki).

## Differences between DXC on Xbox and DXC on Windows

On Windows, shaders are compiled to DXIL, which are then sent to the GPU driver for final compilation. On Xbox, because the target GPU hardware is fixed, shaders are precompiled by default, which allows us to skip the compilation phase at runtime.  

> [!NOTE]
> To compile a shader on Xbox, a root signature must be specified so that the compiler can precompile the shader. If the shader is used at runtime with another root signature, runtime compilation will occur, which is often not desirable. Note that for testing shaders or for tooling, you can completely skip precompilation by using the `__XBOX_DISABLE_PRECOMPILE` define, but this isn't recommended for normal runtime usage.

## Xbox Shader Model Feature Support

<a id="shader-model-support"></a>

Xbox has piecemeal support for optional shader model features starting with
shader model 6.0. If no unsupported optional features are used you can compile
your shaders to target any shader model on Xbox.

Details of the shader model features can be found [on github](https://github.com/microsoft/DirectXShaderCompiler/wiki/Shader-Model). The table below details the support for
shader model features on Xbox.

<table>
<thead>
<tr><th>ShaderModel  </th><th>Feature                             </th><th>Xbox One family</th><th>Xbox Series consoles</th></tr>
</thead>
<tbody>
<tr><td>6.0          </td><td>Wave Intrinsics                     </td><td>Partial <a href="#SM-1">[1]</a></td><td>Yes   </td></tr>
<tr><td>6.0          </td><td>64-Bit Integers                     </td><td>Yes        </td><td>Yes   </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.1          </td><td>SV_ViewID                           </td><td>No         </td><td>No    </td></tr>
<tr><td>6.1          </td><td>SV_Barycentrics                     </td><td>Custom <a href="#SM-2">[2]</a></td><td>Yes    </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.2          </td><td>16-Bit Scalar Types                 </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.2          </td><td>Denorm Mode                         </td><td>No         </td><td>No    </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.3          </td><td>DirectX12 Raytracing (DXR)          </td><td>No         </td><td>Yes   </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.4          </td><td>Packed Dot Product Intrinsics       </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.4          </td><td>Variable Rate Shading               </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.4          </td><td>Library Sub-objects                 </td><td>No         </td><td>Yes   </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.5          </td><td>DXR 1.1                             </td><td>No         </td><td>No <a href="#SM-3">[3]</a></td></tr>
<tr><td>6.5          </td><td>Sampler Feedback                    </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.5          </td><td>Mesh Shader                         </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.5          </td><td>Amplification Shader                </td><td>No         </td><td>Yes   </td></tr>
<tr><td>6.5          </td><td>WaveMatch Intrinsics                </td><td>No         </td><td>No    </td></tr>
<tr><td>6.5          </td><td>WaveMultiPrefix Intrinsics          </td><td>No         </td><td>No    </td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.6          </td><td>New Atomic Operations               </td><td>Yes        </td><td>Yes   </td></tr>
<tr><td>6.6          </td><td>Dynamic Resources                   </td><td>Yes        </td><td>Yes   </td></tr>
<tr><td>6.6          </td><td>IsHelperLane Intrinsic              </td><td>Yes        </td><td>Yes   </td></tr>
<tr><td>6.6          </td><td>Derivative Operations in CS, MS, AS </td><td>No         </td><td>No    </td></tr>
<tr><td>6.6          </td><td>Pack and Unpack Intrinsics          </td><td>No         </td><td>No    </td></tr>
<tr><td>6.6          </td><td>WaveSize                            </td><td>No         </td><td>No    </td></tr>
<tr><td>6.6          </td><td>Raytracing Payload Access Qualifiers</td><td>No         </td><td>No <a href="#SM-4">[4]</a></td></tr>
<tr><td>             </td><td>                                    </td><td>           </td><td>      </td></tr>
<tr><td>6.7          </td><td>GatherRaw                           </td><td>No         </td><td>No    </td></tr>
<tr><td>6.7          </td><td>SampleCmpLevel                      </td><td>No         </td><td>No    </td></tr>
<tr><td>6.7          </td><td>Programmable Texture Offsets        </td><td>No         </td><td>No <a href="#SM-5">[5]</a></td></tr>
<tr><td>6.7          </td><td>Writable MSAA Textures              </td><td>No         </td><td>No <a href="#SM-6">[6]</a></td></tr>
<tr><td>6.7          </td><td>QuadAny/QuadAll                     </td><td>No         </td><td>No    </td></tr>
<tr><td>6.7          </td><td>WaveOpsIncludeHelperLanes           </td><td>No         </td><td>No <a href="#SM-7">[7]</a></td></tr>
</tbody>
</table>

<a id="SM-1">[1]</a> See xbox [Wave Intrinsics](dxc-xbox-intrinsics.md#wave-intrinsics) for the list of support intrinsics and types.

<a id="SM-2">[2]</a> For Xbox One family we cannot rotate vertices to access them in the
provoking vertex order as dictated by the spec so we return in the hw-provided
order. This matches the behavior of the existing Xbox [Barycentric Intrinsics](dxc-xbox-intrinsics.md#manual-interpolation).

<a id="SM-3">[3]</a> We do not support DXR 1.1 RayQuery objects. However, we do support an
Xbox-specific technique called inline traversal that can be used in place
of RayQuery objects.

<a id="SM-4">[4]</a> Payload access qualifiers are ignored on xbox.

On Xbox Series X&#124;S, the shader compiler supports native 16-bit types which can be enabled using the compilation flag  -enable-16bit-types and setting the shader model version to 6.2 or higher. On Xbox Series X&#124;S, it is strongly recommended to use native 16-bit types instead of min-precision types whenever possible.  
In a future release, using -enable-16bit-types will not be needed as native 16-bit types will be enabled by default.

<a id="SM-5">[5]</a> The programmable offsets will generate ISA if attempted to be used, but the
resulting codegen is incorrect and will not work as expected.

<a id="SM-6">[6]</a> This functionality is available through the XB_Store HLSL intrinsic

<a id="SM-7">[7]</a> The [WaveOpsIncludeHelperLanes] attribute will compile, but the Xbox compiler
currently ignores it.


## Known issues

* If you use custom allocators (DxcCreateInstance2), the custom allocators must not be freed until the dxcompiler .dll is unloaded.
* PIX is unable to find .pdbs automatically if the shader is serialized, and the .pdb name doesn't match the hash string. In the future, we'll add an option in PIX to search all .pdbs in your PIX .pdb search path for a matching hash, regardless of the .pdb name.
* DXIL size is on average larger than DXBC size. We're actively working on DXIL size issues.
* The size of the reflection data will be significantly reduced in a future release.
* The PIX HLSL debugger for shaders created with DXC has many issues. We're actively working to improve quality.
* __XBOX_ENABLE_SIGNATURE_PACKING is currently only applicable to vertex-shader and pixel-shader stages.
* We're actively working to improve both compile-time performance and runtime performance. If you have specific shaders that either take too long to compile or aren't meeting your runtime performance expectations, please email us at [AskHLSL@microsoft.com](mailto:AskHLSL@microsoft.com) or contact us on the Xbox forums.

## Understanding GPU compiler phases and terminology

GPU compilers consist of a "front end," which parses an HLSL into an intermediate language that is consumed by the "back end" compiler that does low-level, machine-specific optimizations and produces the GPU machine code.

```
Front end -> Intermediate Language -> Back end 
```

Our old front end compiler (called D3DCompiler or FXC) and our old intermediate language (DXBC) have both been replaced by a new front end compiler (DXCompiler or DXC) and a new intermediate language (DXIL) that are based on the open Clang and LLVM standards. Furthermore, on Xbox, Microsoft has moved from the "SC" back-end codebase to an updated codebase called "NB" that's also based on LLVM. As the complexity of GPU code has increased, we needed to move to a more advanced and flexible technology.

New compiler flow:

```
DXC -> DXIL -> NB
```

<a id="NGGDocumentation"></a>

## NGG Implementation on Xbox compiler (Scarlett only)

NGG (Next Generation Geometry) skips the IA hardware stage and allows for much higher primitive throughput.  

Additional flags that control NGG code generation:

<table>
<tr> <td> __XBOX_PRECOMPILE_NGG </td>
     <td> This flag enables precompile of an NGG shader for enabled output stages.  Currently VS is the only supported stage for automatic NGG. Note that mesh shaders target NGG directly. Must also use D3D12XBOX_PIPELINE_STATE_FLAG_VS_NGG on CreatePSO to enable NGG shaders in the driver. </td>
</tr>
<tr> <td> __XBOX_NGG_PASSTHROUGH </td>
     <td> Enabling the __XBOX_PRECOMPILE_NGG flag will automatically insert culling code. Automatic culling can be explicitly disabled, while keeping the NGG feature, by enabling the "passthrough" shader generation. This may have limited uses for vertex heavy workloads that are known to not cull as much (or too many miss shader-based culling opportunities). </td>
</tr>
</table>

To take advantage of automatic culling the title must

1. Export a `SV_Position` value from the VS with all four components written.

2. Set the `D3D12_RASTERIZER_DESC.CullMode` in the `D3D12_GRAPHICS_PIPELINE_STATE_DESC` to something other than 
  `D3D12_CULL_MODE_NONE`.

The value of `D3D12_RASTERIZER_DESC.FrontCounterClockwise` is read at runtime to
determine the vertex winding order. Currently, the following types of culling
will be performed:

1. Backface culling
2. Zero-area triangle culling
3. View frustum culling

Here is the HLSL implementation of the automatic culling function.

```cpp
    bool CullTriangle(
        float4 posH_0, float4 posH_1, float4 posH_2,
        bool cullBackFace, bool backFaceOrderCW )
    {
        // Test that all points are in front of the camera. W is usually a linear distance in the forward axis. Negative W
        // values are problematic because they invert all the following tests. It's better to cull now and assume positive values.
        float maxW = max(max(posH_0.w, posH_1.w), posH_2.w);
        bool negativeWCull = maxW <= 0.0f;
        if (negativeWCull)
            return true;
        
        // If some of the W values are negative, the triangle straddles the W=0 plane creating an inversion. Let the triangle
        // clipper sort it out. It's not worth the ALU.
        float minW = min(min(posH_0.w, posH_1.w), posH_2.w);
        bool nearPlaneClip = minW <= 0.0f;
        if (nearPlaneClip)
            return false;
    
        // To be correct, we need to fix the order of the vertices provided, know which direction should be culled (or not)
        // and adjust the sign of the test appropriately. A zero determinant should always cull because it has zero-area.
        float discriminant = determinant(float3x3(posH_0.xyw, posH_1.xyw, posH_2.xyw));
        discriminant = backFaceOrderCW ? +discriminant : -discriminant;
        bool isBackFaceOrZeroArea = discriminant <= 0.0f;
        if (cullBackFace && isBackFaceOrZeroArea)
            return true;
        
        bool cullLeft   = (posH_0.x < -posH_0.w) && (posH_1.x < -posH_1.w) && (posH_2.x < -posH_2.w);
        bool cullRight  = (posH_0.x > +posH_0.w) && (posH_1.x > +posH_1.w) && (posH_2.x > +posH_2.w);
        bool cullBottom = (posH_0.y < -posH_0.w) && (posH_1.y < -posH_1.w) && (posH_2.y < -posH_2.w);
        bool cullTop    = (posH_0.y > +posH_0.w) && (posH_1.y > +posH_1.w) && (posH_2.y > +posH_2.w);
        
        if (cullLeft || cullRight || cullBottom || cullTop)
            return true;
    
        return false;
    }
```

### Profitability for enabling NGG

While the ultimate goal is to enable NGG culling by default, currently it is only profitable in a few (one or more) known situations. These are:

* Hardware is bottlenecked by primitive processing (4 prims/clock)
* High vertex/primitive count for the draw with a serpentine mesh (to create long strings of backfacing verts) such that long strings of vertices are culled.
* Numerous memory accesses that contribute to only attributes
* Large number of attribute exports

All of this is predicated on the assumption that there's a large enough number of culled primitives to justify hitting even one of the scenarios above. Full screen draws, world geometry and already existing culling in the engine will depreciate the value of this feature. If the workload is already bottlenecked by pixel rate, NGG culling will also not benefit.

### Future Improvements

This is an initial release which will be improved over time. The planned
improvements include

1. Tune threadgroup size. NGG culling requires allocating LDS. A large threadgroup size restricts the occupancy of the compiled shader due to LDS allocation limits.
2. Enable early exit when the entire threadgroup is culled.
3. Per-primitive exports for non interpolated attributes.
4. Add heuristics to turn off culling when it can be statically determined to not be profitable. Examples:
   1. Duplicate instructions in pre-cull and post-cull shader sections (due to sharing between position and attribute exports).
   2. Position.Z is 0 - flat (2D) triangle that will likely not be culled.
   3. Small subgroup bypass.
   4. Other minor optimizations.

We are also considering adding support for user-defined culling functions that
can be called by the compiler when compiling for NGG.

Please try it out and provide feedback.

## See also

[Xbox console game development (environment and tools)](../_content/TOC.md)

