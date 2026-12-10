---
author: aablackm
title: "Xbox HLSL Extensions"
description: "Describes custom Xbox HLSL extensions."
kindex: Shader Compiler, Xbox HLSL extensions
ms.author: mdougher
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# DXC HLSL Extensions

   *  [Root Signature Flags](#rootsig)
   *  [Groupshared Variables in PS](#groupshareps)
   *  [RW MSAA Textures](#msaatexture)
   *  [RWTexture Atomics](#rwtexture-atomics) 
   *  [Coarse Gradients](#coarse-grad) 
   *  [Gather Level](#gather-level) 


## Root Signature Flags
<a id="rootsig"></a>

This topic describes how to use special root signature flags to control the compiler on Xbox Series X&#124;S only. The following table lists the root signature flags.

<table>
<tr> <th>Root signature flag</th> <th>Description</th> </tr>
<tr> 
    <td>XBOX_FORCE_MEMORY_BASED_ABI</td>
    <td>Required when precompiling shaders that are used in a pipeline state object (PSO) with Amplification Shaders. This assures compatible root signatures register layouts. We don't require that you use Amplification Shaders. We don't recommend when Amplification Shaders aren't used.  To avoid a precompiled shader mismatch, you must set D3D12XBOX_ROOT_SIGNATURE_FLAG_FORCE_MEMORY_BASED_ABI for the runtime root signature.</td>
</tr>
<tr>
    <td>XBOX_RAYTRACING</td>
    <td>Required when precompiling shaders that are used in a PSO for raytracing. To avoid a precompiled shader mismatch, you must set D3D12XBOX_ROOT_SIGNATURE_FLAG_RAYTRACING for the runtime root signature.</td>
</tr>
</table>


## Groupshared variables in PS
<a id="groupshareps"></a>
Groupshared variables are now supported in pixel shaders on both Xbox One and Xbox Series X&#124;S.


## RW MSAA Textures
<a id="msaatexture"></a>
MSAA Textures may be bound directly to a shader using the below texture objects.

The two addition objects are
```cpp
   RWTexture2DMS<T>
   RWTexture2DMSArray<T>
```

Only the methods below are supported on these objects.

For the below, &lt;T&gt; means the template type of the resource (e.g. for RWTexture2DMS&lt;float4&gt;,&lt;T&gt; is float4).

<table>
<tr><th>Method</th></tr>

<tr><td><pre>
&lt;T&gt; Texture2DMS&lt;T&gt;::XB_Load(in int2 coord, in int sampleIndex) 
&lt;T&gt; Texture2DMS&lt;T&gt;::XB_Store(in int2 coord, in int sampleIndex, in T value) 
&lt;T&gt; Texture2DMSArray&lt;T&gt;::XB_Load(in int3 coord, in int sampleIndex) 
&lt;T&gt; Texture2DMSArray&lt;T&gt;::XB_Store(in int3 coord, in int sampleIndex, in T value) 
</pre></td></tr>

</table>

## RWTexture Atomics
<a id="RWTexture-atomics"></a>

The following Xbox extensions preform atomic operations on RWTexture types.  

The opcode used by the extension has the atomic operation encoded in the lower 24 bits and the resource kind encoded in the upper 8 bits of the 32-bit opcode.

```cpp

    enum AtomicOperation  
    {
        Add = 0,
        And = 1,
        Or = 2,
        Xor = 3,         
        IMin = 4,        
        IMax = 5,        
        UMin = 6,        
        UMax = 7,        
        Exchange = 8,    
        Invalid = 9          
    };

    enum ResourceKind
    {
        Invalid = 0
        Texture1D = 1,
        Texture2D = 2,
        Texture2DMS = 3,
        Texture3D = 4
    };

  
    #define MAKE_TEXTURE_ATOMIC_OPCODE( op , resourcekind ) ( (op) | (resourcekind << 24>>) )
 ```

Note that for IMin and IMax, the values sampled from the texture and the value passed to the method are interpreted as signed.

The 32-bit methods only work as member functions on the following types.
```cpp
    RWTexture1D<uint>     
    RWTexture2D<uint>     
    RWTexture2DMS<uint>  
    RWTexture3D<uint>     
```

The 64-bit methods only work as member functions of the following types.  The two 32 bit uints are considered as a single 64 bit number.
```cpp
    RWTexture1D<uint2>    
    RWTexture2D<uint2>    
    RWTexture3D<uint2>    
 ```

<table>
<tr>
<th>Method</th>
<th>Description</th>
</tr>

<tr>
<td><pre>
uint &lt;TexType&gt;::XB_AtomicOp32b(
    in uv,
    in uint value,
    in uint opcode)
</pre></td>
<td>Performs the specified 32 bit atomic operation between "value" and the value sampled at the provided uv coordindates.  The result is both returned and written to the typed buffer. </td>
</tr>

<tr>
<td><pre>
uint64_t &lt;TexType&gt;::XB_AtomicOp64b(
    in uv,
    in uint64_t value,
    in uint opcode)
</pre></td>
<td>Performs the specified 64 bit atomic operation between "value" and the value sampled at the provided uv coordindates.  The result is both returned and written to the typed buffer. </td>
</tr>
</table>


## Coarse Gradients
<a id="coarse-grad"></a>

The following texture sample methods are supported on both Xbox One and Xbox Series X&#124;S.  If the per-pixel gradients in the coarse gradient sample instructions are different in a quad, the entire quad accepts a single gradient and it goes out as a single request instead of unrolling it into four different requests, resulting is an opportunity for increased performance if the quality tradeoff is acceptable.<br>

These methods will map to the image_sample_cd* variants of the sample instructions.<br>

For the below, &lt;T&gt; means the template type of the resource (e.g. for Texture2D&lt;float4&gt;,&lt;T&gt; is float4).

<table>
<tr><th>Method</th> </tr>

<tr><td><pre>
&lt;T&gt; Texture1DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float ddx, in float ddy) 
&lt;T&gt; Texture1DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float ddx, in float ddy, in int offset) 
&lt;T&gt; Texture1DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float ddx, in float ddy, in int offset, in float clamp) 
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; Texture1D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float x, in float ddx, in float ddy)
&lt;T&gt; Texture1D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float x, in float ddx, in float ddy, in int offset)
&lt;T&gt; Texture1D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float x, in float ddx, in float ddy, in int offset, in float clamp)
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float2 ddx, in float2 ddy)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float2 ddx, in float2 ddy, in int2 offset)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float2 ddx, in float2 ddy, in int2 offset, in float clamp)
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; Texture2D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float2 ddx, in float2 ddy)
&lt;T&gt; Texture2D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float2 ddx, in float2 ddy, in int2 offset)
&lt;T&gt; Texture2D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float2 x, in float2 ddx, in float2 ddy, in int2 offset, in float clamp)
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; Texture3D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float3 ddx, in float3 ddy)
&lt;T&gt; Texture3D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float3 ddx, in float3 ddy, in int3 offset)
&lt;T&gt; Texture3D&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float3 ddx, in float3 ddy, in int3 offset, in float clamp)
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float4 x, in float3 ddx, in float3 ddy)
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float4 x, in float3 ddx, in float3 ddy, in float clamp)
</pre></td></tr>

<tr><td><pre>
&lt;T&gt; TextureCube&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float3 ddx, in float3 ddy)
&lt;T&gt; TextureCube&lt;T&gt;::XB_SampleGradCoarse(in sampler s, in float3 x, in float3 ddx, in float3 ddy, in float clamp)
</pre></td></tr>

</table>



## Gather Level

<a id="gather-level"></a>

The following texture sample methods are supported on both Xbox One and Xbox Series X&#124;S.  They are identical to the Gather, GatherRed, GatherGreen, GatherBlue, and GatherAlpha HLSL functions except a user supply mip level can be supplied as an argument.<br>

Note that XB_GatherLevel is identical to Xb_GatherLevelRed<br>

For the below, &lt;T&gt; means the template type of the resource (e.g. for Texture2D&lt;float4&gt;,&lt;T&gt; is float4).

<table>
<tr><th>Method</th> </tr>

<tr><td><pre>
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevel(in sampler s, in float3 x, in float level)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevel(in sampler s, in float3 x, in float level, in int2 offset)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float3 x, in float level)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float3 x, in float level, in int2 offset)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float3 x, in float level)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float3 x, in float level, in int2 offset)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float3 x, in float level)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float3 x, in float level, in int2 offset)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float3 x, in float level)
&lt;T&gt; Texture2DArray&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float3 x, in float level, in int2 offset)

</pre></td></tr>

<tr><td><pre>
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevel(in sampler s, in float2 x, in float level)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevel(in sampler s, in float2 x, in float level, in int2 offset)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float2 x, in float level)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float2 x, in float level, in int2 offset)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float2 x, in float level)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float2 x, in float level, in int2 offset)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float2 x, in float level)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float2 x, in float level, in int2 offset)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float2 x, in float level)
&lt;T&gt; Texture2D&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float2 x, in float level, in int2 offset)
</pre></td></tr>


<tr><td><pre>
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_GatherLevel(in sampler s, in float4 x, in float level)
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float4 x, in float level)
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float4 x, in float level)
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float4 x, in float level)
&lt;T&gt; TextureCubeArray&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float4 x, in float level)

</pre></td></tr>

<tr><td><pre>
&lt;T&gt; TextureCube&lt;T&gt;::XB_GatherLevel(in sampler s, in float3 x, in float level)
&lt;T&gt; TextureCube&lt;T&gt;::XB_GatherLevelRed(in sampler s, in float3 x, in float level)
&lt;T&gt; TextureCube&lt;T&gt;::XB_GatherLevelGreen(in sampler s, in float3 x, in float level)
&lt;T&gt; TextureCube&lt;T&gt;::XB_GatherLevelBlue(in sampler s, in float3 x, in float level)
&lt;T&gt; TextureCube&lt;T&gt;::XB_GatherLevelAlpha(in sampler s, in float3 x, in float level)
</pre></td></tr>

</table>


## See also

[Shader Compiler](./shader-compiler.md)  

