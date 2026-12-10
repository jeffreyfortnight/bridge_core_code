---
author: AlexYatskov
description: Retrieves the labels of the generic controller buttons on the device.
edited: 10/21/2026
kindex: GetControllerButtonLabels
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetControllerButtonLabels
---

# IGameInputDevice::GetControllerButtonLabels

Retrieves the labels of the generic controller buttons on the device.

## Syntax

```cpp
uint32_t GetControllerButtonLabels(
    uint32_t labelArrayCount,
    GameInputLabel* labelArray
);
```

### Parameters

*labelArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *labelArray*. To retrieve all controller button labels, pass the value returned by [GetControllerButtonCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*labelArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(labelArrayCount, return)\
Type: [GameInputLabel](../../../enums/gameinputlabel.md)*

Pointer to an array that receives one label per controller button. Can be `nullptr`, in which case nothing is written and the method returns 0.

### Return value

Type: uint32_t

The number of elements written to *labelArray*. This is the smaller of *labelArrayCount* and the number of controller button labels on the device, or 0 if *labelArray* is `nullptr` or the device has no controller button labels.

## Remarks

Each element is a [GameInputLabel](../../../enums/gameinputlabel.md) value that identifies the marking printed on the corresponding button, if the device reports one.

Call [GetControllerButtonCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to get the number of controller button labels, allocate an array of that size, and then call `GetControllerButtonLabels` to fill it. If *labelArrayCount* is smaller than the number of controller button labels, only the first *labelArrayCount* elements are written. The controller button labels of a device don't change while the device is connected, so you can query them once and cache the result.

Element *i* of the label array describes the button at index *i* of the array returned by [IGameInputReading::GetControllerButtonState](../../igameinputreading/methods/igameinputreading_getcontrollerbuttonstate.md) for readings from this device.

The following example shows how to retrieve the controller button labels of a device.

```cpp
uint32_t buttonCount = device->GetControllerButtonCount();
std::vector<GameInputLabel> buttonLabels(buttonCount);
buttonLabels.resize(device->GetControllerButtonLabels(buttonCount, buttonLabels.data()));

std::unique_ptr<bool[]> buttonStates(new bool[buttonCount]);
uint32_t stateCount = reading->GetControllerButtonState(buttonCount, buttonStates.get());

for (uint32_t i = 0; i < buttonLabels.size() && i < stateCount; ++i)
{
    // buttonLabels[i] is the label of the button whose state is buttonStates[i].
}
```

In GameInput v3 and earlier, this information was available from the `controllerButtonLabels` member of the [GameInputControllerInfo](../../../deprecated/structs/gameinputcontrollerinfo.md) structure, which was referenced by the `controllerInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetControllerButtonCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputLabel](../../../enums/gameinputlabel.md)  
[IGameInputReading::GetControllerButtonState](../../igameinputreading/methods/igameinputreading_getcontrollerbuttonstate.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



