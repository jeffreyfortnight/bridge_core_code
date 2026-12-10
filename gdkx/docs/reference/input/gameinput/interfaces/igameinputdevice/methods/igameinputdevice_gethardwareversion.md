---
author: AlexYatskov
description: Gets the hardware version of the input device.
edited: 10/21/2026
kindex: GetHardwareVersion
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetHardwareVersion
---

# IGameInputDevice::GetHardwareVersion

Gets the hardware version of the input device.

## Syntax

```cpp
void GetHardwareVersion(
    GameInputVersion* version
);
```

### Parameters

*version* &nbsp;&nbsp;\_Out\_\
Type: [GameInputVersion](../../../structs/gameinputversion.md)*

Receives the hardware version of the device.

### Return value

Type: void

## Remarks

Not all devices report a hardware version. If the device doesn't report one, all members of *version* are set to 0.

The hardware version doesn't change for the lifetime of the device object.

In GameInput v3 and earlier, this information was available from the `hardwareVersion` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[GameInputVersion](../../../structs/gameinputversion.md)  
[IGameInputDevice::GetFirmwareVersion](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::GetRevisionNumber](./igameinputdevice_getrevisionnumber.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



