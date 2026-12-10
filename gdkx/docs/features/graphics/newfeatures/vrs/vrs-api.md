---
author: sdgmiller
title: "Variable Rate Shading Direct3D 12 API preview"
description: "Provides an overview of the Direct3D 12 API for Variable Rate Shading."
kindex:
- VRS, Direct3D 12 API
- Variable Rate Shading Direct3D 12 API
ms.author: jianyelu
ms.topic: article
edited: 03/05/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Variable Rate Shading Direct3D 12 API

This topic was created from the [Variable Rate Shading spec](https://github.com/microsoft/DirectX-Specs/blob/main/d3d/VariableRateShading.md) and updated for Xbox Series X&#124;S hardware.

## API
The following section describes the manner in which Variable Rate Shading (VRS) is accessible to applications through Direct3D 12.

### Capability querying

```
enum D3D12_SHADING_RATE_TIER
{
    D3D12_SHADING_RATE_TIER_NOT_SUPPORTED,
    D3D12_SHADING_RATE_TIER_1,
    D3D12_SHADING_RATE_TIER_2,
};

struct D3D12_FEATURE_DATA_D3D12_OPTIONS6
{
    BOOL AdditionalShadingRatesSupported; 
    BOOL PerPrimitiveShadingRateIndependentOfViewportUse;
    D3D12_SHADING_RATE_TIER ShadingRateTier;
    UINT ShadingRateImageTileSize;
};

enum D3D12_FEATURE
{
    // ...
    D3D12_FEATURE_D3D12_OPTIONS6
};

```

To query for Tier 1 capability, an application can, for example:

```
// Check that Tier 1 is supported.
D3D12_FEATURE_DATA_D3D12_OPTIONS6 options;
return 
    SUCCEEDED(m_device->CheckFeatureSupport(
        D3D12_FEATURE_D3D12_OPTIONS6, 
        &options, 
        sizeof(options))) && 
    options.ShadingRateTier == D3D12_SHADING_RATE_TIER_1;

```

### Shading rates

```
enum D3D12_SHADING_RATE
{
    D3D12_SHADING_RATE_1X1 = 0x0, // No change to shading rate.
    D3D12_SHADING_RATE_1X2 = 0x1, // Reduces vertical resolution 2x.
    D3D12_SHADING_RATE_2X1 = 0x4, // Reduces horizontal resolution 2x.
    D3D12_SHADING_RATE_2X2 = 0x5, // Reduces both axes by 2x.
    D3D12_SHADING_RATE_2X4 = 0x6, // Reduce horizontal resolution 2x, vertical by 4x.
    D3D12_SHADING_RATE_4X2 = 0x9, // Reduce horizontal resolution 4x, vertical by 2x.
    D3D12_SHADING_RATE_4X4 = 0xA, // Reduces both axes by 4x.
};
```
The values are organized so that shading rates are easily decomposable into two axes, where each axis's values are compactly represented in logarithmic space.

```
enum D3D12_AXIS_SHADING_RATE
{
    D3D12_AXIS_SHADING_RATE_1X = 0x0,
    D3D12_AXIS_SHADING_RATE_2X = 0x1, 
    D3D12_AXIS_SHADING_RATE_4X = 0x2
};
```

Allowing, for example:

```
#define D3D12_MAKE_COARSE_SHADING_RATE(x,y) ((x) << 2 | (y))
D3D12_MAKE_COARSE_SHADING_RATE(
    D3D12_AXIS_SHADING_RATE_2X, 
    D3D12_AXIS_SHADING_RATE_1X)
```

As a convenience, this can be used to dissect and understand SV_ShadingRate:

```
#define D3D12_GET_COARSE_SHADING_RATE_X_AXIS(x) ((x) >> 2 )
#define D3D12_GET_COARSE_SHADING_RATE_Y_AXIS(y) ((y) & 3 )
```

#### Remarks
 
This data interpretation is geared toward describing the screenspace mask, which can be manipulated by shaders. However, there's no reason not to have a consistent definition of the coarse pixel sizes to be used everywhere, including when setting the command-level shading rate.

### Setting command-level shading rate and combiners
The shading rate, and optionally, combiners, are specified through a command-list method.

```
enum D3D12_SHADING_RATE_COMBINER
{
    D3D12_SHADING_RATE_COMBINER_PASSTHROUGH,
    D3D12_SHADING_RATE_COMBINER_OVERRIDE,
    D3D12_SHADING_RATE_COMBINER_MIN,
    D3D12_SHADING_RATE_COMBINER_MAX,
    D3D12_SHADING_RATE_COMBINER_SUM,
};

class ID3D12GraphicsCommandList5: public ID3D12GraphicsCommandList4
{
public:
    // ...
    virtual void RSSetShadingRate(
        D3D12_SHADING_RATE baseShadingRate, 
        _In_reads_opt_(2) D3D12_SHADING_RATE_COMBINER* combiners) = 0;
};
```

### Preparing the screen-space image
The read-only resource state designating a usable shading rate image is defined as follows.

```
enum D3D12_RESOURCE_STATES
{
    // ...
    D3D12_RESOURCE_STATE_SHADING_RATE_SOURCE
};
```

### Setting the screen-space image
The screen-space image is specified through a command-list method.

```
class ID3D12GraphicsCommandList3: public ID3D12GraphicsCommandList2
{
public:
    // ...
    virtual void RSSetShadingRateImage(ID3D12Resource* image) = 0;
};
```

For example:
```
m_commandList->RSSetShadingRateImage(screenSpaceImage);
```

> [!IMPORTANT]
> On Xbox Series X&#124;S, you must transition the shading rate image into readable state before (on the GPU timeline) setting it.

### Querying the tile size
The tile size is queried from a capability.

```
D3D12_FEATURE_DATA_D3D12_OPTIONS6 options;
return 
    SUCCEEDED(m_device->CheckFeatureSupport(
        D3D12_FEATURE_D3D12_OPTIONS6, 
        &options, 
        sizeof(options))) && 
    UINT tileSize = options.ShadingRateImageTileSize;
```
 
One dimension is retrieved, because the horizontal and vertical dimensions are always the same.
If the system's capability is D3D12_SHADING_RATE_TIER_NOT_SUPPORTED, the tile size returned is 0. 

## See also

[Variable Rate Shading overview](vrs-overview.md)  

[Variable Rate Shading feature design](./vrs-feature.md)  

[Why Variable Rate Shading?](./why-vrs.md)  


