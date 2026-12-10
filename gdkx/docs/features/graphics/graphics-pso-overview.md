---
author: sdgmiller
title: "Serialized & Derived Pipeline State Objects In-Depth"
description: "Provides an in-depth description of Pipeline State Object compilation, serialization, and derivation."
kindex:
- PSO
- Pipeline State Object
- Serialized Pipeline State Object
- Serialized PSO
- Offline PSO
- Derived Pipeline State Object
- Derived PSO
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# Serialized & Derived Pipeline State Objects In-Depth

## Pipeline State Object Compilation

D3D12 provides the Pipeline State Object (PSO) interface for setting up the GPU with shaders and rendering state. Standard cross-platform workflow for creating PSOs is to precompile shaders using DXC in a build time process, then populate a graphics or compute pipeline state descriptor (e.g. **D3D12_GRAPHICS_PIPELINE_STATE_DESC**) with shader bytecode and state at runtime. Driver validation ensures the congruency of inputs/outputs and state for each successive pipeline stage.

On PC, runtime PSO compilation is necessary since the end-user's GPU is generally unknown at build time. The offline DXC process must therefore compile to an intermediate bytecode format, the LLVM-based intermediate representation, DXIL (DirectX Intermediate Language.) Creating the PSO at runtime with one of the available APIs (below) incites the GPU driver to finalize the shader code by compiling the DXIL bytecode down to GPU instructions which then may be executed on the GPU.

_At runtime:_
```
ID3D12RootSignature* rootSig = nullptr;
D3D12CreateRootSignature(0, shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), IID_GRAPHICS_PPV_ARGS(&rootSig));

ComPtr<ID3DBlob> vsBlob = LoadCsoFromFile(vsFilename);
ComPtr<ID3DBlob> psBlob = LoadCsoFromFile(psFilename);

D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
psoDesc.pRootSignature = rootSig;
psoDesc.VS             = { vsBlob->GetBufferPointer(), vsBlob->GetBufferSize() };
psoDesc.PS             = { psBlob->GetBufferPointer(), psBlob->GetBufferSize() };
psoDesc.BlendState     = { ... };
...

ID3D12PipelineState* pso = nullptr;
d3dDevice->CreateGraphicsPipelineState(&psoDesc, IID_GRAPHICS_PPV_ARGS(&pso));

// Render a rabbit, or teapot, or hopefully something cooler
```

Pertinent APIs:
- [**ID3D12Device::CreatePipelineState**](/windows/win32/api/d3d12/nf-d3d12-id3d12device2-createpipelinestate)
- [**ID3D12Device::CreateGraphicsPipelineState**](/windows/win32/api/d3d12/nf-d3d12-id3d12device-creategraphicspipelinestate)
- [**ID3D12Device::CreateGraphicsPipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_creategraphicspipelinestatex)
- [**ID3D12Device::CreateComputePipelineState**](/windows/win32/api/d3d12/nf-d3d12-id3d12device-createcomputepipelinestate)
- [**ID3D12Device::CreateComputePipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createcomputepipelinestatex)


## Serialized Pipeline State Objects

The Xbox platform solidifies the hardware configuration, making shipping an intermediate representation of shader code unnecessary. This allows the PSO compilation process to be moved to a build-time event, removing the title start-up overhead spent creating PSOs. Xbox API extensions were added to serialize PSOs to a binary blob format which can be directly saved to disk. At runtime these blobs can be loaded from disk and deserialized back to a functioning pipeline state. PSOs can still be created at runtime using the standard D3D12 functionality, but serialization provides an avenue to optimize startup speed. 

Since serialized PSOs are shipped in package builds a design pillar is to minimize its memory footprint. Blobs output by **SerializeGraphicsPipelineStateX** should be de-duplicated among all precompiled PSOs to reduce memory requirements. Other metadata irrelevant to its execution is discarded on serialization, which precludes the ability to re-serialize previously deserialized PSOs which fails with a validation message. The serialization APIs (below) aren't available in retail builds. 

Note that the process used to precompile PSOs must use an ID3D12Device created from a platform-targeted library. The D3D12CreateDevice function can be found in the GDK installation's *toolkit* folder, within d3d12_x.h for Xbox One, or d3d12_xs.h for Xbox Series X&#124;S - link against the corresponding d3d12_x.lib or d3d12_xs.lib accordingly. These libraries expect the GDK DLLs to be accessible from the working directory or via the **PATH** system variable. The DLLs live in the *bin* folder behind the corresponding GDK version, e.g. **C:\Program Files (x86)\Microsoft GDK\200804\GXDK\bin** for August 2020 QFE 4.

_At build time:_
```
ComPtr<ID3D12Device> d3dDevice;
D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_GRAPHICS_PPV_ARGS(d3dDevice.ReleaseAndGetAddressOf()));
...

D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = { ... };

ID3D12PipelineState* pso = nullptr;
d3dDevice->CreateGraphicsPipelineState(&psoDesc, IID_GRAPHICS_PPV_ARGS(&pso));

D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE serializedState;
d3dDevice->SerializeGraphicsPipelineStateX(pso, D3D12XBOX_SERIALIZE_FLAGS_NONE, &serializedState);

WriteSerializedStateToFile(filename, serializedState);
```

_At runtime:_
```
ID3D12RootSignature* rootSig = nullptr;
D3D12CreateRootSignature(0, shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), IID_GRAPHICS_PPV_ARGS(&rootSig));

D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE state = ReadSerializedStateFromFile(filename);

// Assume this data is serialized very simply.
D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE deserialized {};
deserialized.pRootSignature = rootSig;

deserialized.PacketSize     = state.pPacket->GetBufferSize();
deserialized.pPacket        = state.pPacket->GetBufferPointer();
deserialized.MetadataSize   = state.pMetadata->GetBufferSize();
deserialized.pMetadata      = state.pMetadata->GetBufferPointer();

if (state.VS != nullptr)
{
    deserialized.VS.GpuInstructionsSize = state.VS.pGpuInstructions->GetBufferSize();
    deserialized.VS.pGpuInstructions    = state.VS.pGpuInstructions->GetBufferPointer();
    deserialized.VS.MetadataSize        = state.VS.pMetadata->GetBufferSize();
    deserialized.VS.pMetadata           = state.VS.pMetadata->GetBufferPointer();
}
...

ID3D12PipelineState* pso = nullptr;
d3dDevice->DeserializeGraphicsPipelineStateX(&deserializeState, IID_GRAPHICS_PPV_ARGS(&pso));

// Render as normal
```

Here's a brief description of each piece of serialized data's contents:

**D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE::pPacket**
- Command Processor execution info
- GPU State for blend/raster/depth-stencil states
- GPU State for RTV/DSV settings
- GPU State for vertex/index processing, tessellation, & stream out
- GPU State for each HW Stage

**D3D12XBOX_SERIALIZE_GRAPHICS_PIPELINE_STATE::pMetadata**
- CRC32 Hash of serialized PSO
- Serialized structure version number
- Validation data
- Compact form of PSO creation arguments
- Input Layout and Stream Output configurations

**D3D12XBOX_SERIALIZE_SHADER::pGpuInstructions**
- Precompiled HW Shader GPU Instructions

**D3D12XBOX_SERIALIZE_SHADER::pMetaData**
- Serialized structure version number
- Shader compiler metadata
- PIX shader info


Pertinent APIs:
- [**ID3D12Device::SerializeGraphicsPipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_serializegraphicspipelinestatex)
- [**ID3D12Device::DeserializeGraphicsPipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializegraphicspipelinestatex)
- [**ID3D12Device::SerializeComputePipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_serializecomputepipelinestatex)
- [**ID3D12Device::DeserializeComputePipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_deserializecomputepipelinestatex)


## Derived Pipeline State Objects

Another feature exposed through the D3D12.X API is 'derived' pipeline state objects. This feature creates lightweight variants of existing PSOs, differing only by hardware state (depth-stencil state, rasterizer state, blend state, sample mask, and shader limits.) Deriving a PSO requires a trivial amount of runtime overhead compared to PSO compilation. This allows the developer to create a single PSO, bound with a common set of shaders, then spin off an arbitrary number of variants paying only the full runtime cost of the initial PSO creation. 

```
D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc {};
...

ID3D12PipelineState* pso = nullptr;
d3dDevice->CreateGraphicsPipelineState(&psoDesc, IID_GRAPHICS_PPV_ARGS(&pso));

D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC derivedDescs[2] {};
derivedDescs[0].Type                           = D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL;
derivedDescs[0].DepthStencilDesc               = psoDesc.DepthStencilState;
derivedDescs[0].DepthStencilDesc.StencilEnable = false;

derivedDescs[1].Type                           = D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_RASTERIZER;
derivedDescs[1].RasterizerDesc                 = psoDesc.RasterizerState;
derivedDescs[1].RasterizerDesc.DepthBias       = -1;

ID3D12PipelineState* derivedPso = nullptr;
d3dDevice->CreateDerivedGraphicsPipelineStateX(pso, 2, &derivedDescs, IID_GRAPHICS_PPV_ARGS(&derivedPso));

// Render as normal
``` 

Pertinent APIs:
- [**ID3D12Device::CreateDerivedGraphicsPipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createderivedgraphicspipelinestatex)
- [**ID3D12Device::CreateDerivedComputePipelineStateX**](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createderivedcomputepipelinestatex)


## Serialized & Derived Pipeline State Objects

Used in conjunction, serialized and derived PSOs garner additional benefit for reducing the package size. Derived PSOs allows titles to minimize the number of serialized PSOs to a subset of the total set used by the title. By de-duplicating PSOs on the properties immutable to derived PSO overrides a 'base' set is arrived at, from which all other title PSOs may be derived.

The canonical use-case of these two features would be:
- Identify the PSOs with unique combinations of root signature, input layout, shader stages, stream outputs, and render targets.
- Serialize this de-duplicated set of base PSOs in an offline process and ship as part of the package.
- Load the base PSOs from file at start-up and derive all PSO variants needed by the title.


## Constraints on Derived Pipeline State Objects

A notable restriction of derived PSOs is that they *cannot* modify compiled shader code. This is why input layouts, render target formats, and stream output settings aren't options in the **D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC**, which require modifying the GPU instructions of the compiled PSO.

The driver chooses the appropriate shader export datatype(s) during PSO compilation - the supported shader export types are 16 or 32-bit uint, sint, unorm, snorm, or float. The driver selects the smallest type whose precision is greater than or equal to the precision of the render target, while also fitting the blending hardware configuration. To implement its choice the driver patches the compiled shader code with the appropriate export instructions, which down-convert the type used for shader operations to the driver-selected export type. Once patched the driver does not modify these finalized GPU instructions.

The final choice of shader export instructions is determined by a few key factors:
- Types and target count to which the HLSL code writes (SV_TargetN)
- Formats and count of the PSO render targets
- Alpha-to-coverage setting
- Blend state settings

Under opaque rendering (blending disabled) the output type(s) could be any of the supported shader export types: 16 or 32-bit uint, sint, unorm, snorm, or float. The value is exported from the shader, converted to the render target type by the Color Block (CB), and finally written to memory. With blending enabled the driver is forced to limit shader export types to either 16 or 32-bit float, as these are the only supported types the CB accepts as inputs to the blending op. The blended value is then type converted to the render target type and written to memory.

These details lead to nuanced constraints on applicable blend state overrides for derived PSOs. The overridden blend state can cause the derived PSO's export requirements to be inconsistent with the choice of export instruction determined during base PSO compilation which became patched into the GPU instructions. If any calculated export is mismatched between base and derived PSOs a validation error is thrown.

Some examples which elicit mismatched export types and would fail validation:

*Example 1* -
```
    - Base PSO writes float4 to a DXGI_FORMAT_R32G32_FLOAT format with no blending
    - Driver selects RG export of 32-bit float
    - Derived PSO enables blending, using source alpha in blend equation (destination factor == 1)
    - Result: Shader doesn't export alpha - CB expects alpha export
```

*Example 2* -
```
    - Base PSO writes float4 to DXGI_FORMAT_R16G16B16A16_UNORM with no blending
    - Driver selects RGBA export of 16-bit UNORM
    - Derived PSO enables blending
    - Result: Shader exports UNORM format - CB expects 16 or 32-bit floats
```

*Example 3* -
```
    - Base PSO writes float2 to DXGI_FORMAT_R32G32_FLOAT format with RenderTargetWriteMask == D3D12_COLOR_WRITE_ENABLE_RED
    - Driver selects R export of 32-bit float
    - Derived PSO changes RenderTargetWriteMask == D3D12_COLOR_WRITE_ENABLE_ALL
    - Result: Shader exports only red - artifacts in green
```

## Are Serialized PSOs Right for You?

Though serialized PSOs were created to reduce package size and runtime costs for shader game content there is certainly non-trivial developmental cost to build and maintain such a build step. Developers often find shipping precompiled shaders with stripped DXIL provides suitable performance for their purposes, which is often already supported by existing content pipelines. The Xbox driver backend has been optimized with several caching mechanisms to reduce runtime memory requirements and PSO compilation time to facilitate this path.

Depending on a title's shader content developers may find one method preferable for package size, runtime memory, or PSO compilation time. Avoiding maintenance on a PSO serialization content pipeline is another point of consideration. Testing both options against your title's content will provide a clearer picture for the best choice for your title.
