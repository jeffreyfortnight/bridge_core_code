---
author: AlexYatskov
description: Retrieves the arcade stick properties of the device, such as the labels of its buttons and stick directions.
edited: 10/21/2026
kindex: GetArcadeStickInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetArcadeStickInfo
---

# IGameInputDevice::GetArcadeStickInfo

Retrieves the arcade stick properties of the device, such as the labels of its buttons and stick directions.

## Syntax

```cpp
bool GetArcadeStickInfo(
    GameInputArcadeStickInfo* info
);
```

### Parameters

*info* &nbsp;&nbsp;\_Out\_\
Type: [GameInputArcadeStickInfo](../../../structs/gameinputarcadestickinfo.md)*

Pointer to a `GameInputArcadeStickInfo` structure that receives the arcade stick properties of the device. If the device doesn't support arcade stick input, every member of the structure is set to zero.

### Return value

Type: bool

`true` if the device supports arcade stick input and *info* was filled in; otherwise, `false`.

## Remarks

The `GetArcadeStickInfo` method copies the arcade stick properties of the device into the caller-provided structure. A device supports arcade stick input when the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindArcadeStick`. If the device doesn't support arcade stick input, `GetArcadeStickInfo` zero-initializes *info* and returns `false`.

The label members describe the markings printed on the corresponding controls, as [GameInputLabel](../../../enums/gameinputlabel.md) values, so you can show matching prompts in your UI. The `extraButtonCount` and `extraAxisCount` members report how many controller buttons and axes the device has beyond the standard arcade stick mapping; use [GetExtraButtonIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetExtraAxisIndexes](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to locate them in the controller state of a reading. Arcade stick state is read from readings by using [IGameInputReading::GetArcadeStickState](../../igameinputreading/methods/igameinputreading_getarcadestickstate.md).

The properties returned by this method are fixed for the lifetime of the device, so you can query them once (for example, when the device connects) and cache the result.

The following example shows how to query the arcade stick properties of a device.

```cpp
GameInputArcadeStickInfo info;
if (device->GetArcadeStickInfo(&info))
{
    GameInputLabel action1 = info.actionButton1Label;
    // ...
}
```

In GameInput v3 and earlier, this information was available from the `arcadeStickInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInputArcadeStickInfo](../../../structs/gameinputarcadestickinfo.md)  
[GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputKind](../../../enums/gameinputkind.md)  
[GameInputLabel](../../../enums/gameinputlabel.md)  
[IGameInputReading::GetArcadeStickState](../../igameinputreading/methods/igameinputreading_getarcadestickstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



