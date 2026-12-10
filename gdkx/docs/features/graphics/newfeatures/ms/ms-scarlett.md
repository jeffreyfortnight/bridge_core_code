---
author: sdgmiller
title: "Mesh Shaders on Xbox Series X&#124;S"
description: "Describes low-level implementation details of the Mesh Shader pipeline on Xbox Series X&#124;S."
kindex:
- MS
- Mesh Shaders, Xbox Series X&#124;S implementation
ms.topic: article
edited: 02/14/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Mesh Shaders on Xbox Series X&#124;S

The Xbox Series X&#124;S family of consoles support the Mesh Shader pipeline as outlined by the Direct3D 12 specification. C++ and Mesh Shader code can be easily shared between both PC and Xbox Series X&#124;S with consistent functionality. The major difference is thread group counts for DispatchMesh. The D3D12 specification allows thread group counts up to 64k for each of X, Y, and Z with the product limited to 2^22. On Xbox the Y and Z thread group counts must be 1, but the X thread group count is not bound by the 64k limit. There are also a few caveats around Pixel Shaders, please see Pixel Shader notes below. As usual, it will most likely be ideal to individually optimize shaders for each platform. 

However, specific characteristics of the Xbox Series X&#124;S GPU necessitate a couple of noteworthy implementation details. Understanding these characteristics will help developers optimize their titles on Xbox Series X&#124;S. The points to note are the behavior of Mesh Shader exports and hardware support for Amplification Shader.

## Mesh Shader exports
Vertex, primitive, and index array exports in Mesh Shaders are implemented by using a regular shader export instruction. The underlying logic of this export instruction is a simple mapping of group thread index to export memory location. For example, the export instruction will export the values from thread index 5 to output slot 5 for each shared output array. 

Oftentimes, shader techniques are implemented by using shader thread exports to multiple or misaligned output slots. In these cases, the shader compiler will do code injection, rendering this implementation nuance opaque to the developer. Mesh Shader authors can freely write to any output slot within the shader, as outlined in the Mesh Shader specification. 

**Figure 1.  Top: an example of aligned writes of threads to a shared output array. Bottom: an example of misaligned writes to a shared output array. The compiler would automatically detect this case and insert fix-up code into the compiled bytecode.**

![Example of an aligned write](ms_aligned.png) 

![Example of a misaligned write](ms_misaligned.png)

Given this hardware caveat, the shader compiler auto-detects and inserts a fix-up step into the compiled shader bytecode to provide the flexibility of misaligned/multiple writes. This step simply realigns the writes for the final shader export instructions. 

The full fix-up routine is shown in the following steps.
1. If necessary, increase the group size to match the largest shared output array length.
2. Allocate enough groupshared memory to store all misaligned export data.
3. Replace misaligned export to groupshared memory store.
4. Threadgroup memory barrier and sync.
5. Load data from groupshared memory.
6. Perform a regular export from groupshared memory.

There are a few implications to keep in mind.
* Group size increases might cause additional waves per threadgroup.
* Realignment groupshared allocations can be quite large.
* Threadgroup sync operation is incurred.

A performance warning will be emitted if the compiler detects a case that requires a fix-up. These implications are important to keep in mind when optimizing Mesh Shaders for Xbox Series X&#124;S. Authoring Mesh Shaders in a way that avoids this automatic fix-up step is advisable to keep Xbox Series X&#124;S Mesh Shader performance predictable.

**Figure 2.  Fix-up step that would be applied to the misaligned write in figure 1.**

![Fix-up step for misaligned writes](ms_misaligned_fixup.png)

## Amplification Shader support
> WARNING:
> Amplification shaders on Xbox Series X&#124;S consoles have known stability and performance issues. Microsoft does not recommend using them on Xbox Series X&#124;S consoles.

The Amplification Shader functionality outlined in the D3D Specification isn't natively supported by the Xbox Series X&#124;S GPU architecture. Despite this fact the GXDK provides a nearly identical interface for using Amplification Shaders on Xbox Series X&#124;S. The only change is that root signatures bound to amplification shader pipeline states must have a new root flag specified. In the C-API that flag is  D3D12XBOX_ROOT_SIGNATURE_FLAG_FORCE_MEMORY_BASED_ABI, or simply XBOX_FORCE_MEMORY_BASED_ABI if specified in HLSL.

Although the interface for amplification shaders is similar we believe it's worth diving into lower-level details to better understand their performance characteristics on Xbox Series X&#124;S. Amplification shaders are essentially compute shaders which write mesh shader threadgroup counts and payload data to memory. The mesh shader threadgroups are then dispatched using these threadgroup counts with the payload data address patched into a shader register.

There is a subtle expectation when discussing amplification shaders that the interstage memory is on-chip and the mesh shader threadgroups are dispatched asynchronously immediately upon retire of the invoking amplification shader threadgroup. These features avoid a round-trip to main memory and eliminates pipeline stalls introduced between shader stages to remove memory hazards. This is where the Xbox Series X&#124;S implementation diverges from the expectation.

The organization of hardware stages in the Xbox Series X&#124;S GPU doesn't provide a path to meet the on-chip interstage memory expectation. Under the hood amplification shaders are compiled as compute shaders, injecting hidden writes to driver-allocated main memory to store threadgroup counts and payload data. This makes the interstage memory subject to latency and bus contention you may see in any unordered access view write/read scenario.

The current (May 2020 GXDK) method of dispatching mesh shader threadgroups is equivalent to the common compute shader dispatch - execute indirect workflow. This method requires a UAV resource barrier between Dispatch and ExecuteIndirect, which incites a pipeline flush to ensure all UAV writes are complete before indirect execution may begin. This is a divergence from the expectation that mesh shader threadgroups are dispatched immediately upon retire of their invoking amplification shader threadgroup.

However, our hardware driver team has plans to optimize away this UAV barrier, but there's no estimate on when it'll be complete. Custom Command Processor microcode can be introduced to automatically kick off the mesh shader threadgroups upon retire of an invoking amplification shader threadgroup. This eliminates the possibility of race conditions between pipeline stages as scheduling is managed on the GPU at runtime. This should bring performance inline with expectations.

## Pixel Shader notes
To ensure that the same Pixel Shader can be used in PSOs with all types of geometry stages, all per primitive inputs to the pixel shader should be declared after per vertex inputs. The hardware natively supports per-primitive outputs and inputs (currently this can only come from Mesh Shaders). However, the hardware is unable to arbitrarily remap per-primitive and per vertex inputs onto arbitrary per-primitive and per-vertex vertex output. The driver does not make copies of Pixel Shaders to patch them and it doesn't rebuild shaders with that in mind during PSO create. This error during a PSO create indicates that the driver is unable to perform remapping and pixel shader inputs will be wrong.
```C++
D3D12 ERROR: [0xFD6B58FC] ID3D12Device::CreateGraphicsPipelineState: Mesh shader to Pixel shader binding failed to validated. Please ensure all per-primitive attributes follow all per-vertex attributes in the pixel shader input signature
```

## See also

[Mesh Shader pipeline overview](ms-overview.md)

[Why Mesh Shaders](./ms-why.md)

[Mesh Shader API overview](ms-api-design.md)

[Mesh Shader pipeline usage](./ms-usage.md)


