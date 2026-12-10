---
author: AlexYatskov
description: Gets the application-local ID of the root device node for the input device.
edited: 10/21/2026
kindex: GetDeviceRootId
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetDeviceRootId
---

# IGameInputDevice::GetDeviceRootId

Gets the application-local ID of the root device node for the input device.

## Syntax

```cpp
void GetDeviceRootId(
    APP_LOCAL_DEVICE_ID* deviceRootId
);
```

### Parameters

*deviceRootId* &nbsp;&nbsp;\_Out\_\
Type: [APP_LOCAL_DEVICE_ID](../reference\system\xuser\structs/app_local_device_id.md)*

Receives the application-local ID of the root device node.

### Return value

Type: void

## Remarks

The root device ID is an application-local ID that identifies the root device node for composite devices. This allows applications to reason about the relationship of individual devices. For example, some gaming keyboards work around the legacy USB limit of eight simultaneous keystrokes by exposing themselves as a composite device with multiple keyboard nodes. These nodes are merged into the "system" keyboard, so this is usually transparent to the user. But when processing per-keyboard input with the GameInput API, understanding this relationship helps applications avoid improper assumptions (for example, that a keystroke always comes from a specific device) when mapping functions to keystrokes.

Devices that report the same root device ID belong to the same composite device. If the device isn't one of several interfaces on a composite device, the root device ID is the same as the ID returned by [IGameInputDevice::GetDeviceId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

In GameInput v3 and earlier, this information was available from the `deviceRootId` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  
[IGameInputDevice::GetDeviceId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputDevice::GetContainerId](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[APP_LOCAL_DEVICE_ID](../reference\system\xuser\structs/app_local_device_id.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



