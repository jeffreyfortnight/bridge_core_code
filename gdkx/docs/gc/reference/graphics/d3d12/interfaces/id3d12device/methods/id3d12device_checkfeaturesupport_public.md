---
author: sdgmiller
title: "CheckFeatureSupport"
description: "Gets information about the features that are supported by the current graphics driver. (ID3D12Device.CheckFeatureSupport)"
kindex: ID3D12Device::CheckFeatureSupport
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-checkfeaturesupport.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CheckFeatureSupport


Gets information about the features that are supported by the current graphics driver.


## Syntax

```cpp
HRESULT CheckFeatureSupport(
    D3D12_FEATURE Feature,
    void  pFeatureSupportData,
    UINT FeatureSupportDataSize
)
```

### Parameters
*Feature*  
Type: D3D12_FEATURE

A constant from the [D3D12_FEATURE](../../../enums/d3d12_feature_public.md) enumeration describing the feature(s) that you want to query for support.


*pFeatureSupportData [in, out]*  
Type: void *

A pointer to a data structure that corresponds to the value of the <i>Feature</i> parameter. To determine the corresponding data structure for each constant, see [D3D12_FEATURE](../../../enums/d3d12_feature_public.md).


*FeatureSupportDataSize*  
Type: UINT

The size of the structure pointed to by the <i>pFeatureSupportData</i> parameter.


### Return value
Type: HRESULT

Returns <b>S_OK</b> if successful. Returns <b>E_INVALIDARG</b> if an unsupported data type is passed to the <i>pFeatureSupportData</i> parameter or if a size mismatch is detected for the <i>FeatureSupportDataSize</i> parameter.


## Remarks

As a usage example, to check for ray tracing support, specify the [D3D12_FEATURE_DATA_D3D12_OPTIONS5](../../../structs/d3d12_feature_data_d3d12_options5_public.md) structure in the <i>pFeatureSupportData</i> parameter. When the function completes successfully, access the <i>RaytracingTier</i> field (which specifies the supported ray tracing tier) of the now-populated <b>D3D12_FEATURE_DATA_D3D12_OPTIONS5</b> structure.

For more info, see [Capability Querying](https://learn.microsoft.com/windows/desktop/direct3d12/capability-querying).

<h3><a id="Hardware_support_for_DXGI_Formats"></a><a id="hardware_support_for_dxgi_formats"></a><a id="HARDWARE_SUPPORT_FOR_DXGI_FORMATS"></a>Hardware support for DXGI Formats</h3>
To view tables of DXGI formats and hardware features, refer to:

<ul>
<li>
[DXGI Format  Support for Direct3D Feature Level 12.1 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/hardware-support-for-direct3d-12-1-formats)
</li>
<li>
[DXGI Format  Support for Direct3D Feature Level 12.0 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/hardware-support-for-direct3d-12-0-formats)
</li>
<li>
[DXGI Format  Support for Direct3D Feature Level 11.1 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/format-support-for-direct3d-11-1-feature-level-hardware)
</li>
<li>
[DXGI Format  Support for Direct3D Feature Level 11.0 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/format-support-for-direct3d-11-0-feature-level-hardware)
</li>
<li>
[Hardware Support for Direct3D 10Level9 Formats](https://learn.microsoft.com/previous-versions/ff471324(v=vs.85))
</li>
<li>
[Format Support for Direct3D Feature Level 10.1 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/format-support-for-direct3d-feature-level-10-1-hardware)
</li>
<li>
[Format Support for Direct3D Feature Level 10.0 Hardware](https://learn.microsoft.com/windows/desktop/direct3ddxgi/format-support-for-direct3d-feature-level-10-0-hardware)
</li>
</ul>

#### Examples

The [D3D1211on12](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12Device::CheckFeatureSupport</b> as follows:



```cpp
inline UINT8 D3D12GetFormatPlaneCount(
_In_ ID3D12Device* pDevice,
DXGI_FORMAT Format
)
{
D3D12_FEATURE_DATA_FORMAT_INFO formatInfo = {Format};
if (FAILED(pDevice->CheckFeatureSupport(D3D12_FEATURE_FORMAT_INFO, &formatInfo, sizeof(formatInfo))))
{
return 0;
}
return formatInfo.PlaneCount;
}

```

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

