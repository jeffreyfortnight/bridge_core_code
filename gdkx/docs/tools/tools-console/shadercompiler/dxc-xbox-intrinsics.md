---
author: M-Stahl
title: "Xbox intrinsics"
description: "The following intrinsics have been added to the Xbox One and Xbox Series X&#124;S DXcompiler. These intrinsics expand into new DXIL that only works on Xbox One or Xbox Series X&#124;S."
kindex: Shader Compiler, Xbox intrinsics
ms.author: mdougher
ms.topic: article
edited: '08/22/2019'
ms.date: '08/01/2022'
permissioned-type: private
---

# DXC compiler intrinsics

The following intrinsics are supported by DXC for Xbox and/or Xbox Series X&#124;S. These intrinsics expand into new DXIL opcodes that only work on Xbox.

Most of these intrinsics correspond to the instruction set by AMD. 

For Xbox One details, see [Reference Guide, Southern Islands Series Instruction Set Architecture](https://developer.amd.com/wordpress/media/2012/12/AMD_Southern_Islands_Instruction_Set_Architecture.pdf).

For Xbox Series X&#124;S details, see ["RDNA 2.0" Instruction Set Architecture](https://developer.amd.com/wp-content/resources/RDNA2_Shader_ISA_November2020.pdf).


   *  [ALU (arithmetic logic unit)](#ID4EOJAC)  
   *  [Conversion](#ID4E1KAE)  
   *  [Pack and Unpack](#ID4E6OAE)  
   *  [Alignment](#align)
   *  [Scalar ALU](#scalar-alu)        
   *  [Typed memory access intrinsics](#ID4E4CAG)  
   *  [Execution context](#ID4EYFAG)
   *  [Global Load/Store](#glob_load_store)
   *  [Scalar Load](#scalar_load)
   *  [Cross lane](#cross-lane)
   *  [Wave intrinsics](#wave-intrinsics)
   *  [Manual interpolation](#manual-interpolation)
   *  [LDS Intrinsics](#lds-intrinsics)
   *  [GDS Intrinics](#gds-intrinsics)
   *  [Xbox Samplers in HLSL](#samplers)
   *  [Special](#special)
   *  [Xbox Series X&#124;S Ray Tracing](#scarlettray)
   *  [Xbox Series X&#124;S 16-bit types](#scarlett16)
   *  [Xbox Series X&#124;S Wave Permute](#scarlettwavepermute)
   *  [Xbox Series X&#124;S Packed Dotproducts](#scarlettpackeddot)
   *  [Xbox Series X&#124;S Timestamps](#scarletttimestamps)
   *  [Xbox Series X&#124;S Gradient Adjustments](#scarletgradadjust)

## ALU (arithmetic logic unit)

<a id="ID4EOJAC"></a>

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<a id="__XB_V_ADD_CO_CI_U32"></a>
<td>
<pre>
   uint3 __XB_V_ADD_CO_CI_U32(
    in uint u0,
    in uint u1,
    in uint2 carry_in);
</pre>
</td>
<td>Performs:
<pre>
Add two unsigned integers and a carry-in. Will set VCC for carry-out (represented by y and z uints of the return value)
   uint2 carry_out = ((u0 + u1 + carry_in) â‰¥ 0x100000000ULL) ? 1 : 0;
   uint sum = u0 + u1 + carry_in;
   return uint3(sum, carry_out);
</pre>
</td>
</tr>

<tr>
<a id="__XB_V_ADD_CO_U32"></a>
<td>
<pre>
   uint3 __XB_V_ADD_CO_U32(
    in uint u0,
    in uint u1);
</pre>
</td>
<td>Performs:
<pre>
Add two unsigned integers. Will set VCC for carry-out (represented by y and z uints of the return value)
   uint2 carry_out = ((u0 + u1) â‰¥ 0x100000000ULL) ? 1 : 0;
   uint sum = u0 + u1;
   return uint3(sum, carry_out);
</pre>
</td>
</tr>

<tr>
<a id="__XB_Cube_ID"></a>
<td>
<pre>
float __XB_Cube_ID(
    float f1,
    float f2,
    float f3);
</pre>
</td>
<td>Performs:
<pre>
if (fabs(f3) >= fabs(f1) &amp;&amp; fabs(f3) >= fabs(f2))
    return f3 &lt; 0 ? 5 : 4;
if (fabs(f2) >= fabs(f1) return f2 &lt; 0 ? 3 : 2;
    return f1 &lt; 0 ? 1 : 0;
</pre>
</td>
</tr>

<tr>
<a id="__XB_Cube_MA"></a>
<td>
<pre>float __XB_Cube_MA(
    float f1,
    float f2,
    float f3);</pre>
</td>
<td>Performs:
<pre>if (fabs(f3) >= fabs(f1) &amp;&amp; fabs(f3) >= fabs(f2))
    return 2*f3;
if (fabs(f2) >= fabs(f1) return 2*f2;
    return 2*f1;</pre>
</td>
</tr>

<tr>
<a id="__XB_Cube_SC"></a>
<td>
<pre>float __XB_Cube_SC(
    float f1,
    float f2,
    float f3);</pre>
</td>
<td>Performs:
<pre>if (fabs(f3) >= fabs(f1) &amp;&amp; fabs(f3) >= fabs(f2))
    return f3 < 0 ? -f1 : f1;
if (fabs(f2) >= fabs(f1))
    return f1;
if (f1 < 0)
    return f3;
return -f3;
</pre>
</td>
</tr>

<tr>
<a id="__XB_Cube_TC"></a>
<td>
<pre>float __XB_Cube_TC(
    float f1,
    float f2,
    float f3);
</pre>
</td>
<td>Performs:
<pre>if (fabs(f3) >= fabs(f1) &amp;&amp; fabs(f3) >= fabs(f2))
    return -f2;
if (fabs(f2) >= fabs(f1))
    return f2 < 0 ? -f3 : f3;
return -f2;</pre>
</td>
</tr>

<tr>
<a id="__XB_FMA_F32"></a>
<td>
<pre>float __XB_FMA_F32(
    in float mul1,
    in float mul2,
    in float add3);</pre>
</td>
<td>Translates to <code>v_fma_f32</code> instruction. Fused single-precision multiply-add. Only for double-precision parts. <code>D.f = S0.f * S1.f + S2.f</code>.</td>
</tr>

<tr>
<a id="__XB_Log_Clamp"></a>
<td>
<pre>__XB_Log_Clamp</pre>
</td>
<td>Base 2 logarithm, result clamped to <code>-MAX_FLOAT</code>.</td>
</tr>

<tr>
<a id="__XB_Max3"></a>
<td>
<pre>
float __XB_Max3_F32(
    in float f1,
    in float f2,
    in float f3);
int __XB_Max3_I32(
    in int i1,
    in int i2,
    in int i3);
uint __XB_Max3_U32(
    in uint u1,
    in uint u2,
    in uint u3);

float16_t __XB_Max3_F16(
    in float16_t f1,
    in float16_t f2,
    in float16_t f3)

int16_t __XB_Max3_I16(
    in int16_t f1, 
    in int16_t f2, 
    in int16_t f3)

uint16_t __XB_Max3_U16(
    in uint16_t f1,
    in uint16_t f2, 
    in uint16_t f3)
</pre>
</td>
<td>Translates to <code>v_fma_f32</code> instruction. Fused single-precision multiply-add. Only for double-precision parts. <code>D.f = S0.f * S1.f + S2.f</code>.</td>
</tr>

<tr>
<a id="__XB_Med3"></a>
<td>
<pre>
float __XB_Med3_F32(
    in float f1,
    in float f2,
    in float f3);

int __XB_Med3_I32(
    in int i1,
    in int i2,
    in int i3);

uint __XB_Med3_U32(
    in uint u1,
    in uint u2,
    in uint u3);

float16_t __XB_Med3_F16(
    in float16_t f1, 
    in float16_t f2,
    in float16_t f3)

int16_t __XB_Med3_I16(
    in int16_t f1,
    in int16_t f2,
    in int16_t f3)

uint16_t __XB_Med3_U16(
    in uint16_t f1, 
    in uint16_t f2, 
    in uint16_t f3)
</pre>
</td>
<td>
Returns the median of three values.
</td>
</tr>

<tr>
<a id="__XB_Min3"></a>
<td>
<pre>
float __XB_Min3_F32(
    in float f1,
    in float f2,
    in float f3);

int __XB_Min3_I32(
    in int i1,
    in int i2,
    in int i3);

uint __XB_Min3_U32(
    in uint u1,
    in uint u2,
    in uint u3);

float16_t __XB_Min3_F16(
    in float16_t f1,
    in float16_t f2,
    in float16_t f3)

int16_t __XB_Min3_I16(
    in int16_t f1,
    in int16_t f2,
    in int16_t f3)

uint16_t __XB_Min3_U16(
    in uint16_t f1,
    in uint16_t f2, 
    in uint16_t f3)

</pre>
</td>
<td>Returns the smallest of three values.</td>
</tr>

<tr>
<a id="__XB_Mul"></a>
<td>
<pre>
int __XB_MulI24(
    in int i1,
    in int i2);

int __XB_MulI24Hi(
    in int i1,
    in int i2);

uint __XB_MulU24(
    in uint u1,
    in uint u2);

uint __XB_MulU24Hi(
    in uint u1,
    in uint u2);

int __XB_MadI24(
    in int i1,
    in int i2,
    in int i3);

uint __XB_MadU24(
    in uint u1,
    in uint u2,
    in uint u3);
</pre>
</td>
<td>
24-bit instructions complete in a single cycle. These instructions read the lower 24 bits of their source and return a 32-bit result.
</td>
</tr>

<tr>
<td>
<pre>__XB_Rcp_Clamp</pre>
</td>
<td>Reciprocal, result clamped to +/- <code>MAX_FLOAT</code>.  Only available on Xbox One. </td>
</tr>

<tr>
<td>
<pre>__XB_Rsq_Clamp</pre>
</td>
<td>Reciprocal square root, result clamped to +/- <code>MAX_FLOAT</code>.  Only available on Xbox One. </td>
</tr>

<tr>
<td>
<pre>
uint2 __XB_NegI64(
    in uint2 i1);

uint2 __XB_ShrI64(
    in uint2 i1,
    in uint u2);
uint2 __XB_ShlU64(
    in uint2 u1,
    in uint u2);
uint2 __XB_ShrU64(
    in uint2 u1,
    in uint u2);

uint2 __XB_AddI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_MulI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_MulU64(
    in uint2 u1,
    in uint2 u2);
uint2 __XB_SubI64(
    in uint2 i1,
    in uint2 i2);

uint2 __XB_DivI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_ModI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_DivU64(
    in uint2 u1,
    in uint2 u2);
uint2 __XB_ModU64(
    in uint2 u1,
    in uint2 u2);

uint2 __XB_MaxI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_MaxU64(
    in uint2 u1,
    in uint2 u2);
uint2 __XB_MinI64(
    in uint2 i1,
    in uint2 i2);
uint2 __XB_MinU64(
    in uint2 u1,
    in uint2 u2);

double<> __XB_I64ToD(
    in uint2 u1);
double<> __XB_U64ToD(
    in uint2 u1);
uint2 __XB_DToI64(
    in double<> d);
uint2 __XB_DToU64(
    in double<> d);

</pre>
</td>
<td>
64-bit intrinsics represent 64-bit values as uint2. Note that for signed div or mod, if the denominator is 0, the result is 0.
</td>
</tr>

<tr>
<td>
<pre>float __XB_V_SIN_F32(float a)</pre>
</td>
<td>returns (a >= -256.0f && a <= 256.0f) ? Sin(2.0f * Pi * a) : 0.0f </td>
</tr>

<tr>
<td>
<pre>float __XB_V_COS_F32(float a)</pre>
</td>
<td> returns (a >= -256.0f && a <= 256.0f) ? Cos(2.0f * Pi * a) : 1.0f </td>
</tr>

<tr>
<td>
<pre>void __XB_DebugBreak()</pre>
</td>
<td> Halts the GPU's execution to allow attaching shader live debugger. </td>
</tr>

<tr>
<td>
<pre>void __XB_PreserveValue(in any&lt;&gt; value)</pre>
</td>
<td> Artificially extend life-time of variables. Normally, variables are no longer guaranteed to be visible in the shader debugger after the last expression using the variable. This intrinsic produces a no-op that uses the variable. For best results, place this intrinsic as late as possible in the scope. </td>
</tr>


</table>

## Conversion

<a id="ID4E1KAE"></a>

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td>
<pre>
int&lt;&gt; __XB_F32ToI32FLR(
    in float&lt;&gt; val);
</pre>
</td>
<td>
Computes:
<code>dst = (int)floor(val);</code>
</td>
</tr>

<tr>
<td>
<pre>
int&lt;&gt; __XB_F32ToI32RPI(
    in float&lt;&gt; val);
</pre>
</td>
<td>
Computes:
<code>dst = (int)floor(val + 0.5f);</code>
</td>
</tr>


</table>


## Pack and Unpack


<a id="ID4E6OAE"></a>

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td>
<pre>
uint&lt;&gt; __XB_BFI(
    in uint&lt;&gt; val,
    in uint&lt;&gt; preserve,
    in uint&lt;&gt; enable);
</pre>
</td>
<td>
Bitfield insert, computes:

<code>u = ((UINT)val & (UINT)preserve) &#124; (~(UINT)val & (UINT)enable);</code>
</td>
</tr>

<tr>
<td>
<pre>
uint&lt;&gt; __XB_BFM(
    in uint&lt;&gt; maskwidth,
    in uint&lt;&gt; maskloc);
</pre>
</td>
<td>
Bitfield mask, computes:

<code>u = (((1i64 << (maskwidth & 0x1f))-1) << (maskloc & 0x1f));</code>
</td>
</tr>

<tr>
<td>
<pre>
int  __XB_IBFE(
    in uint width,
    in uint offset,
    in uint val);
</pre>
</td>
<td>
Where <i>val</i> is the value to extract from, <i>width</i> is the bitfield width, and <i>offset</i> is the bitfield offset. These intrinsics are equivalent to extracting using shift.

<code>((val << n) >> m)</code>

is the same as

<code>xbfe(32-m, m-n, val)</code>.
</td>
</tr>


<tr>
<td>
<pre>
uint __XB_PackF32ToU8(
    float insertvalue,
    uint idx,
    uint uSrc);
</pre>
</td>
<td>
Copies <i>uSrc</i> to result, then converts <i>insertvalue</i> to uint8 and places it in byte <i>idx</i> of result:
<pre>
unsigned uFieldIdx = u2 &amp; 0x3;
unsigned uFieldBitLoc = uFieldIdx * 8;
unsigned uInData = u3 &amp; ~(0xff << uFieldBitLoc);
unsigned char u8 = (unsigned char)f1;
unsigned u8Field = ((unsigned)u8) << uFieldBitLoc;

u = u8Field &#124; uInData;
</pre>
</td>
</tr>


<tr>
<td>
<pre>
uint __XB_UBFE(
    in uint width,
    in uint offset,
    in uint val);
</pre>
</td>
<td>
Where <i>val</i> is the value to extract from, <i>width</i> is the bitfield width, and <i>offset</i> is the bitfield offset. These intrinsics are equivalent to extracting by using shift.

<code>((val << n) >> m)</code>

is the same as

<code>xbfe(32-m, m-n, val)</code>.
</td>
</tr>

<tr>
<td>
<pre>
float&lt;&gt; __XB_UnpackByte0(
    in uint&lt;&gt; x);
float&lt;&gt; __XB_UnpackByte1(
    in uint&lt;&gt; x);
float&lt;&gt; __XB_UnpackByte2(
    in uint&lt;&gt; x);
float&lt;&gt; __XB_UnpackByte3(
    in uint&lt;&gt; x);
</pre>
</td>
<td>
Extracts a single byte from a uint, and converts to a float.
</td>
</tr>

<tr>
<td>
<pre>
uint<> __XB_PackF32ToSNORM16(
    in float<> f1, 
    in float<> f2)
</pre>
</td>
<td>
Translates to <code>v_cvt_pknorm_i16_f32</code> instruction.
<pre>
double fClamp1 = (f1 > 1.0) ? 1.0 :
    (f1 < -1.0 ? -1.0 : f1);
double fClamp2 = (f2 > 1.0) ? 1.0 : 
    (f2 < -1.0 ? -1.0 : f2);
double fNorm1 = (fClamp1 * (double)
    ((1 << 15) - 1));
double fNorm2 = (fClamp2 * (double)
    ((1 << 15) - 1));
int i1 = (short)((fNorm1 >= 0) ? 
    (fNorm1 + 0.5) : (fNorm1 - 0.5));
int i2 = (short)((fNorm2 >= 0) ? 
    (fNorm2 + 0.5) : (fNorm2 - 0.5));
u = ((unsigned)(i2 << 16)) &#124; 
    (unsigned)(unsigned short)i1;
</pre>
</td>
</tr>

<tr>
<td>
<pre>
uint<> __XB_PackF32ToUNORM16(
    in float<> f1,
    in float<> f2)

</pre>
</td>
<td>
Translates to <code>v_cvt_pknorm_u16_f32</code> instruction.
<pre>
double fClamp1 = (f1 > 1.0) ? 1.0 :
(f1 < 0 ? 0.0 : f1);
double fClamp2 = (f2 > 1.0) ? 1.0 : 
    (f2 < 0 ? 0.0 : f2);
double fNorm1 = (fClamp1 * (double)
    ((1 << 16) - 1));
double fNorm2 = (fClamp2 * (double)
    ((1 << 16) - 1));
unsigned u1 = (unsigned)(fNorm1 + 0.5);
unsigned u2 = (unsigned)(fNorm2 + 0.5);
u = ((u2 << 16)) &#124; (unsigned short)u1;
</pre>
</td>
</tr>

<tr>
<td>
<pre>
uint<> __XB_PackI32ToI16(
    in int<> i1,
    in int<> i2)

</pre>
</td>
<td>
Translates to <code>v_cvt_pk_i16_i32</code> instruction.
<pre>
u = (clamp(i2, -0x8000, 0x7fff) << 16) &#124; (clamp(i1, -0x8000, 0x7fff) & 0xffff);
</pre>
</td>
</tr>

<tr>
<td>
<pre>
uint<> __XB_PackU32ToU16(
    in uint<> u1,
    in uint<> u2)

</pre>
</td>
<td>
Translates to <code>v_cvt_pk_u16_u32</code> instruction.
<pre>
u = (min(u2, 0xffff) << 16) &#124; min(u1, 0xffff);
</pre>
</td>
</tr>

<tr>
<td>
<pre>
float __XB_PackF32ToF16RTZ(
    float u1,
    float u2)

</pre>
</td>
<td>
Translates to <code>v_cvt_pkrtz_f16_f32</code> instruction.
<pre>
f = { RoundToZero(float16(u1), RoundToZero(float16(u2) }
</pre>
</td>
</tr>


</table>

## Alignment


<a id="align"></a>

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td>
<pre>
uint __XB_V_ALIGNBIT_B32(in uint S0, in uint S1, in uint S2);
</pre>
</td>
<td>
Aligns a value to the specified bit position. Corresponds to the v_alignbit32 instruction

<code>return = ({S0,S1} >> S2[4:0]) & 0xffffffff.</code>
</td>
</tr>

<tr>
<td>
<pre>
uint __XB_V_ALIGNBYTE_B32(in uint S0, in uint S1, in uint S2);
</pre>
</td>
<td>
Aligns a value to the specified byte position. Corresponds to the v_alignbyte32 instruction

<code>return = ({S0,S1} >> 8*S2[4:0]) & 0xffffffff.</code>
</td>
</tr>

</table>








<a id="scalar-alu"></a>
## Scalar ALU

The following bit-count intrinsics correspond to native GPU scalar instructions. If a nonscalar value is provided to these intrinsics, the compiler will promote it to scalar by using the <b>v_readfirstlane_b32</b> instruction.

<table>
<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>
<tr><td><pre>uint __XB_S_BCNT0_U32(in uint x)</pre>  </td><td>S_BCNT0_I32_B32</td></tr>
<tr><td><pre>uint __XB_S_BCNT0_U64(in uint2 x)</pre>  </td><td>S_BCNT0_I32_B64</td></tr>
<tr><td><pre>uint __XB_S_BCNT1_U32(in uint x)</pre>  </td><td>S_BCNT1_I32_B32</td></tr>
<tr><td><pre>uint __XB_S_BCNT1_U64(in uint2 x)</pre>  </td><td>S_BCNT1_I32_B64</td></tr>
<tr><td><pre>uint __XB_S_BREV_U32(in uint x)</pre>  </td><td>S_BREV_B32</td></tr>
<tr><td><pre>uint __XB_S_BREV_U64(in uint2 x)</pre>  </td><td>S_BREV_B64</td></tr>
<tr><td><pre>uint __XB_S_BSET0_U32(in uint x, in uint bit)</pre>  </td><td>S_BITSET0_B32</td></tr>
<tr><td><pre>uint&lt;2&gt; __XB_S_BSET0_U64(in uint&lt;2&gt; x, in uint bit)</pre>  </td><td>S_BITSET0_B64</td></tr>
<tr><td><pre>uint __XB_S_BSET1_U32(in uint x, in uint bit)</pre>  </td><td>S_BITSET1_B32</td></tr>
<tr><td><pre>uint&lt;2&gt; __XB_S_BSET1_U64(in uint&lt;2&gt; x, in uint bit)  </pre>  </td><td>S_BITSET1_B64</td></tr>
<tr><td><pre>uint __XB_S_FF0_U32(in uint x) </pre>  </td><td>S_FF0_I32_B32</td></tr>
<tr><td><pre>uint __XB_S_FF0_U64(in uint2 x) </pre>  </td><td>S_FF0_I32_B64</td></tr>
<tr><td><pre>uint __XB_S_FF1_U32(in uint x) </pre>  </td><td>S_FF1_I32_B32</td></tr>
<tr><td><pre>uint __XB_S_FF1_U64(in uint2 x) </pre>  </td><td>S_FF1_I32_B64</td></tr>
<tr><td><pre>uint __XB_S_FFO_U32(in uint x) </pre>  </td><td>S_FLBIT_I32_B32</td></tr>
<tr><td><pre>uint __XB_S_FFO_U64(in uint2 x) </pre>  </td><td>S_FLBIT_I32_B64</td></tr>
<tr><td><pre>uint __XB_S_FOSB_U32(in uint x)</pre>  </td><td>S_FLBIT_I32</td></tr>
<tr><td><pre>uint __XB_S_FOSB_U64(in uint2 x)</pre>  </td><td>S_FLBIT_I32_I64</td></tr>  
</table>

## Typed memory access intrinsics

<a id="ID4E4CAG"></a>

High-level shader language (HLSL) buffers are typically accessed via descriptors, which describe the type and layout of the buffer memory to the hardware. The typed access intrinsics impose a format and layout conversion onto the memory access, bypassing the format and layout that's specified by the descriptor.   

There are four types of buffers that support typed access: **Buffer**, **RWBuffer**, **ByteAddressBuffer**, and **RWByteAddressBuffer**. Of these four buffer types, only **RWByteAddressBuffer** currently supports the **TypedStore** intrinsics.

### Typemask  

Typemask is an immediate scalar, which specifies the data and numeric format to be imposed on the memory access.  

The low 4 bits of scalar control data format. The next 3 bits control numeric format. The formats follow the CI GPU hardware convention.  

The following define could be used to construct the type mask:  
```cpp
#define TYPEMASK(__NUMERIC, __DATA) (((__NUMERIC & 0x7) << 4) | (__DATA & 0xf))  
```

<table>
<tr><th>

Data format coding (low 4 bits of scalar)</th></tr>

<tr><th>

Code</th><th>

Data Format</th></tr>

<tr><td>0</td><td>invalid</td></tr>

<tr><td>1</td><td>8</td></tr>

<tr><td>2</td><td>16</td></tr>

<tr><td>3</td><td>8,8</td></tr>

<tr><td>4</td><td>32</td></tr>

<tr><td>5</td><td>16_16</td></tr>

<tr><td>6</td><td>10_11_11</td></tr>

<tr><td>7</td><td>invalid</td></tr>

<tr><td>8</td><td>10_10_10_2</td></tr>

<tr><td>9</td><td>2_10_10_10</td></tr>

<tr><td>10</td><td>8_8_8_8</td></tr>

<tr><td>11</td><td>32_32</td></tr>

<tr><td>12</td><td>16_16_16_16</td></tr>

<tr><td>13</td><td>32_32_32</td></tr>

<tr><td>14</td><td>32_32_32_32</td></tr>

<tr><td>15</td><td>invalid</td></tr>
</table>


<table>
<tr><th>

Numeric format coding (next 3 bits)</th></tr>

<tr><th>

Code</th><th>

Numeric Format</th></tr>

<tr><td>0</td><td>unorm</td></tr>

<tr><td>1</td><td>snorm</td></tr>

<tr><td>2</td><td>uscaled</td></tr>

<tr><td>3</td><td>sscaled</td></tr>

<tr><td>4</td><td>uint</td></tr>

<tr><td>5</td><td>sint</td></tr>

<tr><td>6</td><td>snorm_ogl</td></tr>

<tr><td>7</td><td>float</td></tr>
</table>

<table>
<tr>
        <th>Intrinsic</th>
        <th>Description</th>
</tr>


<tr><td><pre>
type Buffer.XB_TypedLoad(in int x, in int typemask)
</pre></td><td>Buffer Intrinsic</td></tr>

<tr><td><pre>
type RWBuffer.XB_TypedLoad(in int x, in int typemask)
</pre></td><td>RWBuffer Intrinsic</td></tr>

<tr><td><pre>
uint ByteAddressBuffer.XB_TypedLoad(in uint byteOffset, in uint typemask)
uint2 ByteAddressBuffer.XB_TypedLoad2(in uint byteOffset, in uint typemask)
uint3 ByteAddressBuffer.XB_TypedLoad3(in uint byteOffset, in uint typemask)
uint4 ByteAddressBuffer.XB_TypedLoad4(in uint byteOffset, in uint typemask)
</pre></td><td>ByteAddressBuffer Intrinsics</td></tr>

<tr><td><pre>
uint RWByteAddressBuffer.XB_TypedLoad( in uint byteOffset, in uint typemask);
uint2 RWByteAddressBuffer.XB_TypedLoad2( in uint byteOffset, in uint typemask);
uint3 RWByteAddressBuffer.XB_TypedLoad3( in uint byteOffset, in uint typemask);
uint4 RWByteAddressBuffer.XB_TypedLoad4( in uint byteOffset, in uint typemask);
void RWByteAddressBuffer.XB_TypedStore( in uint byteOffset, in uint value, in uint typemask);
void RWByteAddressBuffer.XB_TypedStore2( in uint byteOffset, in uint2 value, in uint typemask);
void RWByteAddressBuffer.XB_TypedStore3( in uint byteOffset, in uint3 value, in uint typemask);
void RWByteAddressBuffer.XB_TypedStore4( in uint byteOffset, in uint4 value, in uint typemask);
</pre></td><td>RWByteAddressBuffer Intrinsics</td></tr>
</table>


## Execution context

<a id="ID4EYFAG"></a>

The following intrinsic return the thread context.

<table>
<tr><th>Intrinsic</th></tr>
<tr><td><pre>uint __XB_GetLaneID()</pre></td></tr>
<tr><td><pre>uint __XB_GetCUID()</pre></td></tr>
<tr><td><pre>uint __XB_GetSEID()</pre></td></tr>
<tr><td><pre>uint __XB_GetSIMDID()</pre></td></tr>
<tr><td><pre>uint __XB_GetWaveID()</pre></td></tr>
</table>

The following intrinsic returns further thread context for Xbox Series X&#124;S (not supported on Xbox One)

<table>
<tr><th>Intrinsic</th></tr>
<tr><td><pre>uint __XB_GetSAID()</pre></td></tr>
</table>

## Global Load/Store

<a id="glob_load_store"></a>

<table>
<tr><th>Intrinsic</th></tr>
<tr><td><pre>uint __XB_global_load_dword(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>uint<3> __XB_global_load_dwordx3(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>uint<2> __XB_global_load_dwordx2(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>uint<4> __XB_global_load_dwordx4(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
</table>
The global_load_dword instruction reads a 32-bit word of data from the global memory of the GPU.

Inputs:
* address: The memory address in the global memory from where the data will be read
* offset: (Optional - Scarlett only) Immediate 12-bit signed byte offset (valid range: -2048 to 2047)
* flags:  (Optional - Scarlett only) flags to control cache behavior.

Please use the following defines in your code that represents the meaning of each cache control bit:

<table>
<tr><th>Cache Control Definition for Loads</th></tr>
<tr><td><pre>#define XB_CACHE_SLC 0x1</pre></td><td>"system level coherent" - this bit controls L2 behavior</td></tr>
<tr><td><pre>#define XB_CACHE_DLC 0x2</pre></td><td>"device level coherent" - this bit controls L1 behavior</td></tr>
<tr><td><pre>#define XB_CACHE_GLC 0x4</pre></td><td>"group level coherent" - this bit controls L0 behavior</td></tr>
</table>

Outputs:
* A 32-bit word of data read from the specified address in the global memory

<table>
<tr><th>Intrinsic</th></tr>
<tr><td><pre>void __XB_global_store_dword(in u64 address, in uint val, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>void __XB_global_store_dwordx2(in u64 address, in uint<2> val, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>void __XB_global_store_dwordx3(in u64 address, in uint<3> val, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>void __XB_global_store_dwordx4(in u64 address, in uint<4> val, in uint offset = 0, in uint flags = 0)</pre></td></tr>
</table>
The global_store_dword instruction writes a 32-bit word of data to the global memory of the GPU.

Inputs:
* address: The memory address in the global memory where the data will be written
* val: A 32-bit word of data to be written to the global memory
* offset: (Optional - Scarlett only) Immediate 12-bit signed byte offset (valid range: -2048 to 2047)
* flags:  (Optional - Scarlett only) flags to control cache behavior.

Please use the following defines in your code that represents the meaning of each cache control bit:

<table>
<tr><th>Cache Control Definition for Stores</th></tr>
<tr><td><pre>#define XB_CACHE_SLC 0x1</pre></td><td>"system level coherent" - this bit controls L2 behavior</td></tr>
<tr><td><pre>#define XB_CACHE_DLC 0x2</pre></td><td>"device level coherent" - this bit controls L1 behavior</td></tr>
<tr><td><pre>#define XB_CACHE_GLC 0x4</pre></td><td>"group level coherent" - this bit controls L0 behavior</td></tr>
</table>

Outputs:
* The written data stored in the specified address in the global memory

## Scalar load instructions
<a id="scalar_load"></a>

<table>
<tr><th>Intrinsic</th></tr>
<tr><td><pre>uint __XB_s_load_dword(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>uint<2> __XB_s_load_dwordx2(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
<tr><td><pre>uint<4> __XB_s_load_dwordx4(in u64 address, in uint offset = 0, in uint flags = 0)</pre></td></tr>
</table>
The s_load_dword instruction reads a 32-bit word of data from scalar memory of the GPU via the scalar data path.

Inputs:
* address: The memory address in the scalar memory from where the data will be read
* offset: (Optional - Scarlett only) Immediate 21-bit signed byte offset (valid range: -1,048,576 to 1,048,575)
* flags:  (Optional - Scarlett only) flags to control cache behavior.

Please use the following defines in your code that represents the meaning of each cache control bit (note that 0x1 is missing as SLC is not supported for scalar loads, but the other defines were kept as is to be consistent with other memory instructions):

<table>
<tr><th>Cache Control Definition for Loads</th></tr>
<tr><td><pre>#define XB_CACHE_DLC 0x2</pre></td><td>"device level coherent" - this bit controls L1 behavior</td></tr>
<tr><td><pre>#define XB_CACHE_GLC 0x4</pre></td><td>"group level coherent" - this bit controls K$ (scalar L0 cache) behavior</td></tr>
</table>

> [!NOTE]
> It is not possible to be coherent with CPU using this path. All scalar load instructions will use L2 as an LRU cache.

Outputs:
* A 32-bit word of data read from the specified address in scalar memory


## Cross lane

<a id="cross-lane"></a>

A lane is said to be "active on entry" if its lane's mask bit was enabled on entry to the shader. Sample and gradient operations can require that all lanes in an active lane's quad are enabled, and the compiler activates these lanes when needed using the **s_wqm_b32** instruction.

The compiler reserves the right to enable helper lanes and by default, their values will be included by all cross lane operations. If it's desired to exclude helper lanes, you must write code to test them away. For example, the following expression returns 1 if the current lane was active on entry.

<code>bool fWasActiveOnEntry = __XB_V_CNDMASK_B32(__XB_GetEntryActiveMask64(), uint2(0,1));</code>

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td><pre>uint2 __XB_Ballot64(in uint condition);</pre></td>
<td>Pass Boolean to ballot instruction. Output is a mask, one bit for each thread in the wave. For each thread, the bit is true if the condition was true for that thread.</td>
</tr>

<tr>
<td><pre>uint2 __XB_GetEntryActiveMask64();</pre></td>
<td>Returns the value of the EXEC execution mask upon shader entry.</td>
</tr>

<tr>
<td>
<pre>
type __XB_LaneSwizzle(
    in numeric32_only&lt;&gt; value,
    in uint&lt;&gt; offset10);
</pre>
</td>
<td>
Used to quickly move register values between threads in a wave. Note that the <b>offset10</b> param must be a constant literal (compile time constant). Performs:
<pre>
Char * pOffset = &offset10;

if (offset[15]) {
  for (i = 0; i < 32; i+=4) {
    thread_out[i+0] = thread_in[i+pOffset[1:0] ];
    thread_out[i+1] = thread_in[i+pOffset[3:2] ];
    thread_out[i+2] = thread_in[i+pOffset[5:4] ];
    thread_out[i+3] = thread_in[i+pOffset[7:6] ];
  }
}
else {
  for (i = 0; i < 32; i++) {
    j = ((i & pOffset[4:0]) &#124; pOffset[9:5]) ^
          pOffset[14:10];
    thread_out[i] = thread_in[j];
  }
}
</pre>
</td>
</tr>

<tr>
<td><pre>type __XB_MakeUniform(type)</pre></td>
<td>
<p>An intrinsic to promote values from being wave variant to wave invariant. This information is propagated to allow operations and expressions to be evaluated on scalar units instead of vector units. The performance of the shader compiler benefits if you mark scalar values with the <b>__XB_MakeUniform</b> intrinsic. Vector to scalar promotion optimization is on by default. However, if you need to disable this feature, use the fxc define /D __XBOX_DISABLE_V_TO_S.</p>

<p>If a fundamentally vector value is promoted to scalar, the compiler does so with the <b>v_readfirstlane_b32</b> instruction, which will read the value from the active lane with the lowest laneid. This may be a helper lane.</p>
</td>
</tr>

<tr>
<td><pre>uint __XB_MBCNT64(in uint2 operandToMask);</pre></td>
<td>Returns number of 1 bits in <i>operandToMask</i> from 0th bit to <i>LaneID</i>'th bit.</td>
</tr>

<tr>
<td><pre>type __XB_ReadLane(
    in any&lt;&gt; value,
    in int lane);
</pre></td>
<td>Reads a value from the given lane. Lane argument must be uniform (shared in sreg between all waves.) If lane argument isn't uniform, the compiler will load its value to sreg by using the <b>__XB_MakeUniform</b> intrinsic.</td>
</tr>

<tr>
<td><pre>type __XB_ReadLastLane(
    in any&lt;&gt; value);
</pre></td>
<td>
Reads a value from the highest live lane. The intrinsic is implemented as follows:
<pre>
type __XB_ReadLastLane(in type value) {
    uint NumLeadingZeroes = firstbithigh(exec);
    uint HighestLaneId = (isWave32 ? 31 : 63) - NumLeadingZeroes;
    return __XB_ReadLane(value, HighestLaneId);
}
</pre>

</td>
</tr>

<tr>
<td><pre>uint __XB_V_CNDMASK_B32(in uint2 m, in uint2 r);</pre></td>
<td>Corresponds to CI <b>v_cndmask_b32</b> instruction. Returns a vector uint:
<pre>((__XB_ShrU64(m, __XB_GetLaneId())) &amp; 1) ? r.y : r.x</pre></td>
</tr>

<tr>
<td><pre>
$type1 __XB_WriteLane(
    in numeric32_only old_value,
    in int lane,
    in $type1 new_value);
</pre></td>
<td>Assigns a new value to <b>vgpr</b> if <code>current_lane == lane</code>: <b>new_value</b> and <b>lane</b> must be in <b>sgpr</b> (wave invariant). If they aren't, values will be moved to <b>sgpr</b> by using <b>readfirstlane</b>. Performs:
<pre>
dst = (lane == WaveGetLaneIndex()) ? new_value : old_value
</pre>
</td>
</tr>

</table>

## Wave intrinsics

<a id="wave-intrinsics"></a>

Xbox Series X&#124;S supports all standard [shader model 6.0 Wave Intrinics](https://github.com/microsoft/DirectXShaderCompiler/wiki/Wave-Intrinsics).

For Xbox One, we support the following shader model 6.0 wave intrinsics. No support for 16-bit overloads. The wave reduction ops (e.g. WaveActiveSum) are only supported for uint, int, and float overloads.
* WaveActiveAllEqual
* WaveActiveAllTrue
* WaveActiveAnyTrue
* WaveActiveBallot
* WaveActiveBitAnd
* WaveActiveBitOr
* WaveActiveCountBits
* WaveActiveMax
* WaveActiveMin
* WaveActiveSum
* WaveGetLaneCount
* WaveGetLaneIndex
* WaveIsFirstLane
* WaveReadLaneAt
* WaveReadLaneFirst


The below Xbox specific wave intrinsics are still supported and they perform operations on the input value from all live threads in a wave.  These intrinsics will exclude helper lanes in their operations. 

> [!NOTE]
> Results are undefined if all live lanes are helper lanes.


<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td><pre>float&lt;&gt; __XB_WaveAdd_F32(in float&lt;&gt; x);</pre></td>
<td>Return sum of x for all active lanes</td>
</tr>

<tr>
<td><pre>uint&lt;&gt; __XB_WaveAND(in uint&lt;&gt; x);</pre></td>
<td>Bitwise AND value of x for all active lanes</td>
</tr>

<tr>
<td><pre>float&lt;&gt; __XB_WaveMax_F32(in float&lt;&gt; x);</pre></td>
<td>Return float max x for all active lanes</td>
</tr>

<tr>
<td><pre>int&lt;&gt; __XB_WaveMax_I32(in int&lt;&gt; x);</pre></td>
<td>Return int max for all active lanes</td>
</tr>

<tr>
<td><pre>uint&lt;&gt; __XB_WaveMax_U32(in uint&lt;&gt; x);</pre></td>
<td>Return unsigned max for all active lanes</td>
</tr>

<tr>
<td><pre>float&lt;&gt; __XB_WaveMin_F32(in float&lt;&gt; x);</pre></td>
<td>Return float min x for all active lanes</td>
</tr>

<tr>
<td><pre>int&lt;&gt; __XB_WaveMin_I32(in int&lt;&gt; x);</pre></td>
<td>Return int min for all active lanes</td>
</tr>

<tr>
<td><pre>uint&lt;&gt; __XB_WaveMin_U32(in uint&lt;&gt; x);</pre></td>
<td>Return unsigned min for all active lanes</td>
</tr>

<tr>
<td><pre>uint&lt;&gt; __XB_WaveOR(in uint&lt;&gt; x);</pre></td>
<td>Bitwise OR value of x for all active lanes</td>
</tr>

<tr>
<td><pre>uint&lt;&gt; __XB_IsHelperLane();</pre></td>
<td>Returns true if the current lane is a helper lane.</td>
</tr>

</table>

## Manual interpolation

<a id="manual-interpolation"></a>

The following shader function can be used to retrieve the three raw color interpolands for a triangle, and there are six intrinsic functions that can be used to retrieve the different kinds of barycentric coordinates for the current pixel. This enables a shader to operate on custom packed interpolants, which can be used to save space in the parameter buffer.   

<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td><pre>
interptype __XB_GetRawInterpoland(
    in numeric value,
    in uint channel)
</pre></td>
<td>Returns the raw value of a corner of the triangle. 0, 1 or 2 are the names of the three corners (the channel parameter). This call also instructs the driver to set the interpolant fetch into "passthrough" mode, so that the raw value will reach the shader. Normally, the hardware substitutes channel1-channel0 for channel1, and channel2-channel0 for channel2 to simplify the math needed in the shader. This behavior isn't compatible with normal interpolant access. There is currently no warning in d3dcompiler when an interpolant is used both ways.</td>
</tr>

</table>

The following intrinsics get the barymetric coordinates of the current pixel being processed by the pixel shader in a call such as:

<code>
barycentric.xy = __XB_GetBarycentricCoords_Linear_Center();
</code>


<table>

<tr>
<th>Intrinsic</th>
<th>Description</th>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Linear_Center()
</pre></td>
<td>Linear interpolation of coordinates between inputs, which is the default.</td>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Linear_Centroid()
</pre></td>
<td>Linear interpolation of coordinates with the centroid modifier applied, which may improve anti-aliasing.</td>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Linear_Sample()
</pre></td>
<td>Linear interpolation of pixel coordinates, but at the sample location rather than at the pixel center.</td>
</tr>
<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Linear_Center()
</pre></td>
<td>Linear interpolation of coordinates between inputs, which is the default.</td>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Noperspective_Center()
</pre></td>
<td>Perspective-correction isn't applied.</td>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Noperspective_Centroid()
</pre></td>
<td>The centroid modifier is applied to nonperspective positioning.</td>
</tr>

<tr>
<td><pre>
float2 __XB_GetBarycentricCoords_Noperspective_Sample()
</pre></td>
<td>The sample modifier is applied to nonperspective positioning.</td>
</tr>

</table>

## LDS Intrinsics

<a id="lds-intrinsics"></a>

<table>

<tr>
<th>Intrinsics</th>
<th>Description</th>
</tr>
<tr><td>Read Intrinsics</td><td></td></tr>
<tr>
<td><pre>
int __XB_LdsReadI8(
    in groupshared,
    in uint byteOffset)
int __XB_LdsReadI16(
    in groupshared,
    in uint byteOffset)
int __XB_LdsReadI32(
    in groupshared,
    in uint byteOffset)
uint __XB_LdsReadU8(
    in groupshared,
    in uint byteOffset)
uint __XB_LdsReadU16(
    in groupshared,
    in uint byteOffset)
uint __XB_LdsReadU32(
    in groupshared,
    in uint byteOffset)
</pre></td>
<td>
<pre>
Read a single byte/word/dword from groupshared memory.
Integer variants (LdsReadI*) are sign extended up to 32 bits.
Unsigned variants (LdsReadU*) are zero extended up to 32 bits.

Example use:
groupshared int buffer[32];
...
uint byte_offset = ...
int value = __XB_LdsReadU32(buffer[0], byte_offset);
</pre>
</td>
<tr><td>Write Intrinsics</td><td></td></tr>
<tr>
<td><pre>
void __XB_LdsWriteB8(
    in groupshared,
    in uint byteOffset,
    in uint value)
void __XB_LdsWriteB16(
    in groupshared,
    in uint byteOffset,
    in uint value)
void __XB_LdsWriteB32(
    in groupshared,
    in uint byteOffset,
    in uint value)
void __XB_LdsWriteB64(
    in groupshared,
    in uint byteOffset,
    in u64 value)
</pre></td>
<td>
<pre>
Write a single byte/word/dword/qword to groupshared memory

Example use:
groupshared int buffer[32];
...
uint value = ...
uint byte_offset = ...
__XB_LdsWriteB32(buffer[0], byte_offset, value);
</pre>
</td>
</tr>
</table>

## GDS Intrinsics

<a id="gds-intrinsics"></a>

| Intrinsic | Description |
| --- | --- |
| <pre>uint __XB_GdsOrderedCount(</br>       in uint vsrc0,</br>        in uint flags);</pre> | Implements the ds_ordered_count instruction in the shader to support Ordered Append. Only 4 are allowed to execute per shader. Only supported in Compute Shaders.

The 'flags' argument has the following definition:
| Bits | Name | Description |
| --- | --- | --- |
| [15:2] | gdsOffset | Starting "base" at which counters can be referenced. Note that bits [1:0] are ignored.|
| [22:18] | oaIndex | Final GDS memory location (in dwords) is "gdsOffset + oaIndex". Note that bits [17:16] are ignored. Maximum value of final address must be <64k (no error checking on this). |
| [23] | release | This bit must be set on the last __XB_GdsOrderedCount executed by the hardware, or when "gdsOffset + oaIndex" points to a different counter |
| [24] | done | This bit must be set on the last __XB_GdsOrderedCount executed by the hardware (or it will hang).

Please note that the intrinsic will by default insert an immediate wait to ensure safe execution in the presence of multiple intrinsics. The hardware requires that each ordered count instruction is executed in order across all waves launched on the chip. There is a define added to suppress this behavior (__XBOX_DISABLE_WAITCNT_FOR_ORDERED_COUNT) if this is undesirable for performance. Please read the documentation for that define for the caveats.

The only atomic function supported using this intrinsic is 'add'.

## Xbox Samplers in HLSL

<a id="samplers"></a>

For Xbox One and Xbox Series X&#124;S, it is possible to create samplers using HLSL.  The below Xbox HLSL instrinics are modeled after the Xbox CreateSamplerX routines.  Specific enum values can be used from d3d12_x.h on Xbox One d3d12_xs.h on Xbox Series X&#124;S.

```cpp
SamplerState __XB_CreateSamplerState( 
  uint Flags,
  uint FilterMag,
  uint FilterMin,
  uint FilterMip,
  uint FilterZ,
  uint FilterMode,
  uint AddressU,
  uint AddressV,
  uint AddressW,
  float MinLOD,
  float MaxLOD,
  float MipLODBias,
  float MipLODBiasSecondary,
  uint MaxAnisotropy,
  float AnisotropyBias,
  uint AnisotropyThreshold,
  uint  ComparisonFunc,
  float BorderColor0,
  float BorderColor1,
  float BorderColor2,
  float BorderColor3,
  uint PerformanceMip,
  uint PerformanceZ,

  // The following are only supported on Xbox Series X|S.  
  // They are ignored on Xbox One
  uint MinMipSlopeU,
  uint MinMipOffsetU,
  uint MinMipSlopeVOrW,
  uint MinMipOffsetVOrW
);
SamplerState   __XB_CreateSamplerComparisonState( 
  uint Flags,
  uint FilterMag,
  uint FilterMin,
  uint FilterMip,
  uint FilterZ,
  uint FilterMode,
  uint AddressU,
  uint AddressV,
  uint AddressW,
  float MinLOD,
  float MaxLOD,
  float MipLODBias,
  float MipLODBiasSecondary,
  uint MaxAnisotropy,
  float AnisotropyBias,
  uint AnisotropyThreshold,
  uint  ComparisonFunc,
  float BorderColor0,
  float BorderColor1,
  float BorderColor2,
  float BorderColor3,
  uint PerformanceMip,
  uint PerformanceZ,

  // The following are only supported on Xbox Series X|S.  
  // They are ignored on Xbox One
  uint MinMipSlopeU,
  uint MinMipOffsetU,
  uint MinMipSlopeVOrW,
  uint MinMipOffsetVOrW
);
```



## Special

<a id="special"></a>

| Intrinsic | Description |
| --- | --- |
| <pre>>uint2 __XB_MemTime()</pre> | This intrinsic is intended as a means for shader to obtain random values. It uses the shader cycle counter for this purpose. It isn't meaningful to use this value to profile or measure a shader's execution time. Instead, we recommend [PIX](../pix/pix.md) for profiling. |
| <pre>uint _XB_BaseVertexLocation()</pre> | Returns the BaseVertexLocation from the DrawIndexedInstanced api call. |
| <pre>uint __XB_StartInstanceLocation()</pre> | Returns the StartInstanceLocation from the DrawIndexedInstanced api call. |

## Xbox Series X&#124;S Ray Tracing 

<a id="scarlettray"></a>

| Intrinsic | Description |
| --- | --- |
| <pre>uint4 __XB_BvhIntersectRay(</br>    uint4 bvhDescriptor,</br>    uint nodePointer,</br>    float ray_extent,</br>    float3 ray_origin,</br>    float3 ray_direction,</br>    float3 inv_ray_direction</br>)</pre> | This intrinsic accesses the image_bvh_intersect_ray instruction used typically for raytracing. For further details on the behaviour of this instruction, its arguments and the expected memory format of a BVH node refer to [Raytracing hardware design](../../../features/graphics/newfeatures/raytracing/rt-hardware-design.md). | 
| <pre>uint4 __XB_BvhMakeDescriptor(</br>    uint64_t baseAddress,</br>    uint64_t sizeInBytes,</br>    uint boxGrowingAmount,</br>    bool boxSortingEnabled,</br>    bool triangleMode</br>)</pre> | This intrinsic builds and returns a descriptor ready to be used in the __XB_BvhIntersectRay intrinsic. For further details on exact layout of a BVH descriptor and the function of each element please refer to [Raytracing hardware design](../../../features/graphics/newfeatures/raytracing/rt-hardware-design.md). |

## Xbox Series X&#124;S 16-bit types

<a id="scarlett16"></a>

To enable native 16-bit types on Xbox Series X&#124;S, the minimum supported shader model version is 6.2 and the flag "-enable-16bit-types" must be used during compilation.

#### Reinterpret Cast

<table>
<tr>
<td><pre>float __XB_AsFloat(in numeric16_only_t2 input)</pre></td> <td>Reinterprets a vec2 of 16-bit integer type or a vec2 of half-precision floating point type as a single-precision floating point type.</a>.</td> 
</tr>
<tr>
<td><pre>float16_t2 __XB_AsHalf(in numeric32_only input)</pre></td> <td>Reinterprets a 32-bit integer type of single-precision floating point type as a vec2 of half-precision floating point type.</a>.</td> 
</tr>
<tr>
<td><pre>uint __XB_AsUInt(in numeric16_only_t2 input)</pre></td> <td>Reinterprets a vec2 of 16-bit integer type or a vec2 of half-precision floating point type as a 32-bit unsigned integer type.</a>.</td> 
</tr>
<tr>
<td><pre>uint16_t2 __XB_AsUInt16(in numeric32_only input)</pre></td> <td>Reinterprets a 32-bit integer type or a single-precision floating point type as a vec2 of 16-bit unsigned integer type.</a>.</td> 
</tr>
</table>

#### Packing

| Intrinsic | Description |
| --- | --- |
| <pre>float __XB_V_PACK_B32_F16(float16_t a, float16_t b)</pre> | Maps to the instruction `v_pack_b32_f16` which packs two half-precision floating point values together. D[31:16].f16 = b.f16 and D[15:0].f16 = a.f16.</td>
</tr>

</table>

#### Packed Math

The shader compiler on Xbox Series X&#124;S now supports automatic generation of packed-math instructions without requiring the explicit use of intrinsics and is enabled by default. While this optimization can potentially speed up 16-bit arithmetic and can also lower register use, in some cases, it may also have additional overhead to pack or extract 16-bit values in or from 32-bit registers. 

When the overhead (to pack or extract 16-bit values) exceeds the speed-up expected from packed math arithmetic, then packed-math can be disabled by passing the flag "-opt-disable 16bit-packed-math" during compilation. In this scenario, users can still use packed-math in a more fine-grained way using the intrinsics as listed in the table below.

Note that in the future, the shader compiler may employ heuristics to automatically decide when it is advantageous to enable or disable packed-math optimization.

| Intrinsic | Description |
| --- | --- |
| <pre>float16_t2 __XB_V_PK_ADD_F16(float16_t2 a, float16_t2 b)</pre> | Packed 16-bit float add.  Maps to  `v_pk_add_f16`. |
| <pre>float16_t2 __XB_V_PK_MUL_F16(float16_t2 a, float16_t2 b)</pre> | Packed 16-bit float multiply.  Maps to  `v_pk_mul_f16`. |
| <pre>float16_t2 __XB_V_PK_FMA_F16(float16_t2 a, float16_t2 b, float16_t2 c)</pre> | Packed 16-bit float multiply-add.  Maps to  `v_pk_fma_f16`. |
| <pre>float16_t2 __XB_V_PK_MIN_F16(float16_t2 a, float16_t2 b)</pre> | Packed 16-bit float min.  Maps to  `v_pk_min_f16`. |
| <pre>float16_t2 __XB_V_PK_MAX_F16(float16_t2 a, float16_t2 b)</pre> | Packed 16-bit float max.  Maps to  `v_pk_max_f16`. |
| <pre>int16_t2 __XB_V_PK_ADD_I16(int16_t2 a, int16_t2 b)</pre> | Packed 16-bit integer add.  Maps to  `v_pk_add_i16`. |
| <pre>int16_t2 __XB_V_PK_SUB_I16(int16_t2 a, int16_t2 b)</pre> | Packed 16-bit integer subtract.  Maps to  `v_pk_sub_i16`. |
| <pre>int16_t2 __XB_V_PK_MAD_I16(int16_t2 a, int16_t2 b, int16_t2 c)</pre> | Packed 16-bit integer fused-multiply-add.  Maps to  `v_pk_mad_i16`. |
| <pre>int16_t2 __XB_V_PK_MIN_I16(int16_t2 a, int16_t2 b)</pre> | Packed 16-bit integer min.  Maps to  `v_pk_min_i16`. |
| <pre>int16_t2 __XB_V_PK_MAX_I16(int16_t2 a, int16_t2 b)</pre> | Packed 16-bit integer max.  Maps to  `v_pk_max_i16`. |
| <pre>uint16_t2 __XB_V_PK_MIN_U16(uint16_t2 a, uint16_t2 b)</pre> | Packed 16-bit unsigned integer min.  Maps to  `v_pk_min_u16`. |
| <pre>uint16_t2 __XB_V_PK_MAX_U16(uint16_t2 a, uint16_t2 b)</pre> | Packed 16-bit unsigned integer max.  Maps to  `v_pk_max_u16`. |
| <pre>uint16_t2 __XB_V_PK_MUL_LO_U16(uint16_t2 a, uint16_t2 b)</pre> | Packed 16-bit unsigned integer muliply.  Maps to  `v_pk_mul_lo_u16`. |
| <pre>int16_t2 __XB_V_PK_LSHLREV_B16(uint16_t2 a, uint16_t2 shift)</pre> | Packed 16-bit logical shift left.  Maps to  `v_pk_lshlrev_b16`. |
| <pre>int16_t2 __XB_V_PK_LSHRREV_B16(uint16_t2 a, uint16_t2 shift)</pre> | Packed 16-bit logical shift right. Maps to  `v_pk_lshrrev_b16`. |
| <pre>int16_t2 __XB_V_PK_ASHRREV_I16(uint16_t2 a, uint16_t2 shift)</pre> | Packed 16-bit arithmetic shift right (preserve sign bit).  Maps to  `v_pk_ashrrev_i16`. |


## Xbox Series X&#124;S Wave Permute

Allow data to be swizzled arbitrarily across 32 lanes.<br>
These intrinsics map directly to the ds_permute_b32 and ds_bpermute_b32 hardware instructions.<br>
Note that in Wave64 mode, the instruction is executed as if it were to independent Wave32s.  Each half of the Wave64 uses indices in the 0-31 range.<br>
Also note that lane index needs to be multplied by 4.  For example, writing/reading to/from lane 5 would mean setting index to 5*4 = 20. 

<a id="scarlettwavepermute"></a>

<table>

<tr>
<td><pre>uint __XB_ds_permute(uint index, uint value)</pre></td> <td>(Scatter)  Sends the value to the specified lane index.  Multiple writes to the same lane index get the value written by the highest index.  Unwritten values are set to 0.</td> 
</tr>

<tr>
<td><pre>uint __XB_ds_bpermute(uint index, uint value)</pre></td> <td>(Gather)  Reads the value from the specified lane index.</td> 
</tr>

</table>


## Xbox Series X&#124;S Packed Dot Products

In addition to the [SM 6.4 Packed Dot Product Intrinsics](https://github.com/microsoft/DirectXShaderCompiler/wiki/Shader-Model-6.4), the following additional intrinsics are available on Xbox Series X&#124;S consoles.

<a id="scarlettpackeddot"></a>

<table>

<tr><td><pre>float __XB_V_DOT2_F32_F16(in float16_t2 a, in float16_t2 b, in float c)</pre></td><td>returns dot(a,b) + c, the two dimentional dot product of two packed 16-bit floats plus a third float.</td></tr>

<tr><td><pre>int __XB_V_DOT2_I32_I16(in int16_t2 a, in int16_t2 b, in int c)</pre></td><td>returns dot(a,b) + c, the two dimentional dot product of two packed 16-bit signed integers plus a third integer.</td></tr>

<tr><td><pre>uint __XB_V_DOT2_U32_U16(in uint16_t2 a, in uint16_t2 b, in uint c)</pre></td><td>returns dot(a,b) + c, the two dimentional dot product of two packed unsigned 16-bit integers plus a third unsigned integer.</td></tr>

<tr><td><pre>int __XB_V_DOT4_I32_I8(in uint a, in uint b, in int c)</pre></td><td>returns dot(a,b) + c, the four dimentional dot product of four packed 8-bit signed integers plus a third signed integer.</td></tr>

<tr><td><pre>uint __XB_V_DOT4_U32_U8(in uint a, in uint b, in uint c)</pre></td><td>returns dot(a,b) + c, the four dimentional dot product of four packed 8-bit unsigned integers plus a third unsigned integer.</td></tr>

<tr><td><pre>int __XB_V_DOT8_I32_I4(in uint a, in uint b, in int c)</pre></td><td>returns dot(a,b) + c, the eight dimentional dot product of eight packed 4-bit signed integers plus a third signed integer.</td></tr>

<tr><td><pre>uint __XB_V_DOT8_U32_U4(in uint a, in uint b, in uint c)</pre></td><td>returns dot(a,b) + c, the eight dimentional dot product of eight packed 4-bit unsigned integers plus a third unsigned integer.</td></tr>


</table>


## Xbox Series X&#124;S Timestamps

The following additional timestamp intrinsics are available on Xbox Series X&#124;S consoles.
<a id="scarletttimestamps"></a>

<table>

<tr><td><pre>uint64_t __XB_s_memrealtime()</pre></td><td>Returns the current real time clock value which ticks at 100 Mhz.  This intrinsic corresponds directly to the s_memrealtime instruction</td></tr>

<tr><td><pre>uint64_t __XB_s_memtime()</pre></td><td>Returns the current 64 bit timestamp value which ticks at the same frequency as the GPU.  This intrinsic corresponds directly to the s_memtime instruction</td></tr>


</table>


## Xbox Series X&#124;S Gradient Adjustments
<a id="scarletgradadjust"></a>


<table>

<tr><td><pre>SamplerState __XB_SetSamplerGradientMatrix(in SamplerState s, in uint deriv_adjust);</pre></td><td>
This function is to enable adjusting the computed LOD by a uniform value per sample instruction. It takes a sampler and returns another sampler that has the gradient (deriv) adjust fields modified based on the values in 'deriv_adjust'. Format of 'deriv_adjust' is a 2x2 matrix of S1.6 fixed point values. <br>

Examples Usage:<br>
```cpp
uint QuantizeMatrix(float2x2 mat)
{
    const uint a = int(mat[0][0] * 64.0f) & 0xFF;
    const uint b = int(mat[0][1] * 64.0f) & 0xFF;
    const uint c = int(mat[1][0] * 64.0f) & 0xFF;
    const uint d = int(mat[1][1] * 64.0f) & 0xFF;
    return (d << 24) | (c << 16) | (b << 8) | (a << 0);
}
float3 SampleGradientAdjust(Texture2D<float3> tex, float2 uv)
{
    const uint derivAdjust = QuantizeMatrix(float2x2(0.5f, 0.0f, (FrameIndexMod2 == 0 ? -0.5f : +0.5f), 1.0f));
    SamplerState adjustSampler = __XB_SetSamplerGradientMatrix(defaultSampler, derivAdjust);
    return tex.Sample(adjustSampler, uv);
}
```

</td></tr>


</table>


## See also

[Shader Compiler](./shader-compiler.md)

