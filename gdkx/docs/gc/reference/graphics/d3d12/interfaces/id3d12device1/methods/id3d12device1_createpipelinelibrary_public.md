---
author: sdgmiller
title: "CreatePipelineLibrary"
description: "Creates a cached pipeline library."
kindex: ID3D12Device1::CreatePipelineLibrary
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9ae255c36e6dbcbd143439a2d6306c06030e2fa3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device1-createpipelinelibrary.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device1::CreatePipelineLibrary


Creates a cached pipeline library. For pipeline state objects (PSOs) that are expected to share data together, grouping them into a library before serializing them means that there's less overhead due to metadata, as well as the opportunity to avoid redundant or duplicated data being written to disk.

You can query for **ID3D12PipelineLibrary** support with <b>[ID3D12Device::CheckFeatureSupport](../../id3d12device/methods/id3d12device_checkfeaturesupport_public.md)</b>, with <b>[D3D12_FEATURE_SHADER_CACHE](../../../enums/d3d12_feature_public.md)</b> and <b>[D3D12_FEATURE_DATA_SHADER_CACHE](../../../structs/d3d12_feature_data_shader_cache_public.md)</b>. If the *Flags* member of <b>[D3D12_FEATURE_DATA_SHADER_CACHE](../../../structs/d3d12_feature_data_shader_cache_public.md)</b> contains the flag <b>[D3D12_SHADER_CACHE_SUPPORT_LIBRARY](../../../enums/d3d12_shader_cache_support_flags_public.md)</b>, the **ID3D12PipelineLibrary** interface is supported. If not, then **DXGI_ERROR_NOT_SUPPORTED** will always be returned when this function is called.


## Syntax

```cpp
HRESULT CreatePipelineLibrary(
    const void  pLibraryBlob,
    SIZE_T BlobLength,
    const IID & riid,
    void  ppPipelineLibrary
)
```

### Parameters
*pLibraryBlob*  
Type: const void *

If the input library blob is empty, then the initial content of the library is empty. If the input library blob is not empty, then it is validated for integrity, parsed, and the pointer is stored. The pointer provided as input to this method must remain valid for the lifetime of the object returned. For efficiency reasons, the data is not copied.


*BlobLength*  
Type: SIZE_T

Specifies the length of *pLibraryBlob* in bytes.


*riid*  
Type: const IID &

Specifies a unique REFIID for the [ID3D12PipelineLibrary](../../id3d12pipelinelibrary/id3d12pipelinelibrary_public.md) object. Typically set this and the following parameter with the macro `IID_PPV_ARGS(&Library)`, where **Library** is the name of the object.


*ppPipelineLibrary*  
Type: void **

Returns a pointer to the created library.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/win32/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10), including **E_INVALIDARG** if the blob is corrupted or unrecognized, **D3D12_ERROR_DRIVER_VERSION_MISMATCH** if the provided data came from an old driver or runtime, and **D3D12_ERROR_ADAPTER_NOT_FOUND** if the data came from different hardware.

If you pass `nullptr` for *pPipelineLibrary* then the runtime still performs the validation of the blob but avoid creating the actual library and returns S_FALSE if the library would have been created.

Also, the feature requires an updated driver, and attempting to use it on old drivers will return DXGI_ERROR_UNSUPPORTED.


## Remarks

A pipeline library enables the following operations.

- Adding pipeline state objects (PSOs) to an existing library object (refer to [StorePipeline](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_storepipeline_public.md)).
- Serializing a PSO library into a contiguous block of memory for disk storage (refer to [Serialize](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_serialize_public.md)).
- De-serializing a PSO library from persistent storage (this is handled by <b>CreatePipelineLibrary</b>).
- Retrieving individual PSOs from the library (refer to [LoadComputePipeline](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadcomputepipeline_public.md) and [LoadGraphicsPipeline](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadgraphicspipeline_public.md)).

At no point in the lifecycle of a pipeline library is there duplication between PSOs with identical sub-components.

A recommended solution for managing the lifetime of the provided pointer while only having to ref-count the returned interface is to leverage [ID3D12Object::SetPrivateDataInterface](../../id3d12object/methods/id3d12object_setprivatedatainterface_public.md), and use an object which implements <b>IUnknown</b>, and frees the memory when the ref-count reaches 0.

### Thread Safety

The pipeline library is thread-safe to use, and will internally synchronize as necessary, with one exception: multiple threads loading the same PSO (via [**LoadComputePipeline**](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadcomputepipeline_public.md),
[**LoadGraphicsPipeline**](../../id3d12pipelinelibrary/methods/id3d12pipelinelibrary_loadgraphicspipeline_public.md), or [**LoadPipeline**](../../id3d12pipelinelibrary1/methods/id3d12pipelinelibrary1_loadpipeline_public.md)) should synchronize themselves, as this act may modify the state of that pipeline within the library in a non-thread-safe manner.

## Examples

See the [Direct3D 12 pipeline state cache sample](https://github.com/microsoft/DirectX-Graphics-Samples/tree/master/Samples/Desktop/D3D12PipelineStateCache).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [ID3D12Device1](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
* [Direct3D 12 pipeline state cache sample](https://github.com/microsoft/DirectX-Graphics-Samples/tree/master/Samples/Desktop/D3D12PipelineStateCache)


