---
author: AlexYatskov
description: Gets the firmware version of the input device.
edited: 10/21/2026
kindex: GetFirmwareVersion
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetFirmwareVersion
---

# IGameInputDevice::GetFirmwareVersion

Gets the firmware version of the input device.

## Syntax

```cpp
void GetFirmwareVersion(
    GameInputVersion* version
);
```

### Parameters

*version* &nbsp;&nbsp;\_Out\_\
Type: [GameInputVersion](../../../structs/gameinputversion.md)*

Receives the firmware version of the device.

### Return value

Type: void

## Remarks

Not all devices report a firmware version. If the device doesn't report one, all members of *version* are set to 0.

The firmware version is read when the device connects and doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `firmwareVersion` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputVersion](../../../structs/gameinputversion.md)  
[IGameInputDevice::GetHardwareVersion](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



