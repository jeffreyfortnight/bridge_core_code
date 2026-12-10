---
author: AlexYatskov
description: Gets the product ID of the input device.
edited: 10/21/2026
kindex: GetProductId
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetProductId
---

# IGameInputDevice::GetProductId

Gets the product ID of the input device.

## Syntax

```cpp
uint16_t GetProductId();
```

### Parameters

This method has no parameters.

### Return value

Type: uint16_t

The product ID that identifies the input device as a product of its vendor, or 0 if the device doesn't report a product ID.

## Remarks

Product IDs are assigned by the device vendor, so a product ID is meaningful only in combination with the vendor ID returned by [IGameInputDevice::GetVendorId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

The product ID doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `productId` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::GetVendorId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::GetRevisionNumber](./igameinputdevice_getrevisionnumber.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



