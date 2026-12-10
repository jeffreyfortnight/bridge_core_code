---
author: AlexYatskov
description: Gets the vendor ID of the input device.
edited: 10/21/2026
kindex: GetVendorId
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetVendorId
---

# IGameInputDevice::GetVendorId

Gets the vendor ID of the input device.

## Syntax

```cpp
uint16_t GetVendorId();
```

### Parameters

This method has no parameters.

### Return value

Type: uint16_t

The vendor ID that identifies the manufacturer of the input device, or 0 if the device doesn't report a vendor ID.

## Remarks

The vendor ID, together with the product ID returned by [IGameInputDevice::GetProductId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), identifies a specific device model. For USB and Bluetooth devices, these are typically the same vendor and product IDs that the device reports to the operating system. Use [IGameInputDevice::GetRevisionNumber](./igameinputdevice_getrevisionnumber.md) to distinguish between hardware revisions of the same product.

The vendor ID doesn't change for the lifetime of the device object.

The following example checks whether a device matches a specific vendor and product ID.

```cpp
bool IsDeviceModel(
    IGameInputDevice* device,
    uint16_t vendorId,
    uint16_t productId) noexcept
{
    return device->GetVendorId() == vendorId &&
           device->GetProductId() == productId;
}
```

In GameInput v3 and earlier, this information was available from the `vendorId` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::GetProductId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::GetRevisionNumber](./igameinputdevice_getrevisionnumber.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



