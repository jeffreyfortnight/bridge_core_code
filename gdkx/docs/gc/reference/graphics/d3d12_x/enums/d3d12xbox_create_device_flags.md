---
author: sdgmiller
title: "D3D12XBOX_CREATE_DEVICE_FLAGS (Xbox One family)"
description: "Defines flags that are used to create a device."
kindex: D3D12XBOX_CREATE_DEVICE_FLAGS
ms.author: snene
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_CREATE_DEVICE_FLAGS (Xbox One family)  

Defines flags that are used to create a device.

## Syntax

```cpp
typedef enum D3D12XBOX_CREATE_DEVICE_FLAGS
{
    D3D12XBOX_CREATE_DEVICE_FLAG_NONE = 0x00000000,
    D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR = 0x00000001,
    D3D12XBOX_CREATE_DEVICE_FLAG_VALID_FLAGS = 0x00000001,
} D3D12XBOX_CREATE_DEVICE_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12XBOX_CREATE_DEVICE_FLAG_NONE | No flags are set. |
| D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR | Enables automatic conversion of SDR content to HDR when presenting to the display. An HDR display mode still needs to be set by calling **XDisplayTryEnableHdrMode**. If the display mode is set to SDR, the flag has no effect. |
| D3D12XBOX_CREATE_DEVICE_FLAG_VALID_FLAGS | Mask for the full set of valid flags. |

## Remarks

The following structure and functions use this enumeration:

* [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../structs/d3d12xbox_create_device_parameters.md)

## Requirements

**Header:** d3d12_x.h

**Supported platforms:** Xbox One family

## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

