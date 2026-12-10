---
ms.author: alyatsko
author: AlexYatskov
description: GameInput API member.
edited: 10/21/2026
kindex: GameInput
ms.date: 10/21/2026
ms.topic: article
permissioned-type: public
title: GameInput API members
---

# GameInput

GameInput APIs are used to capture human input from a wide range of devices, such as game controllers, flight sticks, racing wheels, and touch input.

> [!NOTE]
> This page documents the current (latest) GameInput API. Version history for each member is noted in the individual reference pages. Members that existed only in older API versions are listed in the [Removed Members](#removed-members) section below. Note newer runtimes for the API support all available versions of the API, so removed members can still be used with the headers for olders versions.

## Interfaces

| Interface                                                                                                  | Description                                                                                |
| ---                                                                                                        | ---                                                                                        |
| [IGameInputDevice](./interfaces/igameinputdevice/igameinputdevice.md)                                        | Defines an input device.                                                                   |
| [IGameInputDispatcher](./interfaces/IGameInputDispatcher/igameinputdispatcher.md)                            | Provides manual control over scheduling the background tasks managed by the GameInput API. |
| [IGameInputForceFeedbackEffect](./interfaces/igameinputforcefeedbackeffect/igameinputforcefeedbackeffect.md) | Describes a force feedback effect on a compatible input device.                            |
| [IGameInputMapper](./interfaces/igameinputmapper/igameinputmapper.md)                                        | Provides information on how GameInput maps a device.                                       |
| [IGameInputRawDeviceReport](./interfaces/igameinputrawdevicereport/igameinputrawdevicereport.md)             | Represents a raw byte buffer passed to or from an input device.                            |
| [IGameInputReading](./interfaces/igameinputreading/igameinputreading.md)                                     | Contains the data for a single input update.                                               |
| [IGameInput](./interfaces/igameinput/igameinput.md)                                                          | A per-process singleton that provides access to the device input stream.                   |

## Functions

| Function                                                                        | Description                                                            |
| ---                                                                             | ---                                                                    |
| [GameInputCreate](./functions/gameinputcreate.md)                                 | Retrieves an instance of the IGameInput interface.                     |
| [GameInputDeviceCallback](../reference\input\gameinput\functions/gameinputdevicecallback.md)                 | Defines a callback for device events, such as connection and disconnection. |
| [GameInputInitialize](./functions/gameinputinitialize.md)                         | Retrieves an instance of the IGameInput interface for a specific API version. |
| [GameInputReadingCallback](../reference\input\gameinput\functions/gameinputreadingcallback.md)               | Defines a callback for new reading arrival events.                     |

## Structures

| Structure                                                                                 | Description                                                            |
| ---                                                                                       | ---                                                                    |
| [GameInputArcadeStickInfo](../reference\input\gameinput\structs/gameinputarcadestickinfo.md)                           | Details the characteristics of an arcade stick.                        |
| [GameInputArcadeStickState](../reference\input\gameinput\structs/gameinputarcadestickstate.md)                         | Provides the current status of an arcade stick.                        |
| [GameInputAxisMapping](./structs/gameinputaxismapping.md)                                   | Describes how an axis maps to the controller.                          |
| [GameInputButtonMapping](./structs/gameinputbuttonmapping.md)                               | Describes how a button maps to the controller.                         |
| [GameInputColor](./structs/gameinputcolor.md)                                               | Describes an RGB color for device lighting.                            |
| [GameInputControllerSwitchInfo](../reference\input\gameinput\structs/gameinputcontrollerswitchinfo.md)                 | Specifies a switch on an input device.                                 |
| [GameInputFlightStickInfo](../reference\input\gameinput\structs/gameinputflightstickinfo.md)                           | Details the characteristics of a flight stick.                         |
| [GameInputFlightStickState](../reference\input\gameinput\structs/gameinputflightstickstate.md)                         | Provides the current status of a flight stick.                         |
| [GameInputForceFeedbackConditionParams](./structs/gameinputforcefeedbackconditionparams.md) | Defines certain physical aspects of a force-feedback effect.           |
| [GameInputForceFeedbackConstantParams](./structs/gameinputforcefeedbackconstantparams.md)   | Defines a constant physical aspect of a force-feedback effect.         |
| [GameInputForceFeedbackEnvelope](./structs/gameinputforcefeedbackenvelope.md)               | Defines an envelope that modifies a force-feedback effect.             |
| [GameInputForceFeedbackMagnitude](./structs/gameinputforcefeedbackmagnitude.md)             | Defines the magnitude of the force exerted by a force-feedback effect. |
| [GameInputForceFeedbackMotorInfo](../reference\input\gameinput\structs/gameinputforcefeedbackmotorinfo.md)             | Provides information about the force-feedback motor.                   |
| [GameInputForceFeedbackParams](./structs/gameinputforcefeedbackparams.md)                   | Defines the API-supported attributes of a force-feedback effect.       |
| [GameInputForceFeedbackPeriodicParams](./structs/gameinputforcefeedbackperiodicparams.md)   | Defines the parameters for a periodic force-feedback effect.           |
| [GameInputForceFeedbackRampParams](./structs/gameinputforcefeedbackrampparams.md)           | Defines the parameters for a ramp force-feedback effect.               |
| [GameInputGamepadInfo](../reference\input\gameinput\structs/gameinputgamepadinfo.md)                                   | Details the characteristics of a gamepad.                              |
| [GameInputGamepadState](../reference\input\gameinput\structs/gameinputgamepadstate.md)                                 | Provides the current status of a gamepad input device.                 |
| [GameInputHapticInfo](../reference\input\gameinput\structs/gameinputhapticinfo.md)                                     | Details the characteristics of a haptic feedback motor.                |
| [GameInputKeyState](../reference\input\gameinput\structs/gameinputkeystate.md)                                         | Provides the current state of a key on a keyboard.                     |
| [GameInputKeyboardInfo](../reference\input\gameinput\structs/gameinputkeyboardinfo.md)                                 | Details the characteristics of a keyboard.                             |
| [GameInputMouseInfo](../reference\input\gameinput\structs/gameinputmouseinfo.md)                                       | Details the characteristics of a mouse.                                |
| [GameInputMouseState](../reference\input\gameinput\structs/gameinputmousestate.md)                                     | Provides the current status of a mouse.                                |
| [GameInputRacingWheelInfo](../reference\input\gameinput\structs/gameinputracingwheelinfo.md)                           | Details the characteristics of a racing wheel.                         |
| [GameInputRacingWheelState](../reference\input\gameinput\structs/gameinputracingwheelstate.md)                         | Provides the current status of a racing wheel.                         |
| [GameInputRawDeviceReportInfo](../reference\input\gameinput\structs/gameinputrawdevicereportinfo.md)                   | Describes a raw device report.                                         |
| [GameInputRumbleParams](./structs/gameinputrumbleparams.md)                                 | Describes a rumble effect produced by a controller.                    |
| [GameInputSensorsInfo](../reference\input\gameinput\structs/gameinputsensorsinfo.md)                                   | Details the characteristics of the available sensors.                  |
| [GameInputSensorsState](../reference\input\gameinput\structs/gameinputsensorsstate.md)                                 | Provides the current status of a device's sensors.                     |
| [GameInputTouchContact](./structs/gameinputtouchcontact.md)                                 | Describes a single contact on a touch surface.                         |
| [GameInputTouchSurfaceInfo](../reference\input\gameinput\structs/gameinputtouchsurfaceinfo.md)                         | Details the characteristics of a touch surface.                        |
| [GameInputUsage](./structs/gameinputusage.md)                                               | Describes a specific HID usage.                                        |
| [GameInputVersion](./structs/gameinputversion.md)                                           | Describes a four-part version number.                                  |

## Enumerations

| Enumeration                                                                   | Description                                                                                     |
| ---                                                                           | ---                                                                                             |
| [GameInputArcadeStickButtons](../reference\input\gameinput\enums/gameinputarcadestickbuttons.md)           | Enumerates inputs from an arcade stick.                                                         |
| [GameInputDeviceFamily](../reference\input\gameinput\enums/gameinputdevicefamily.md)                       | Enumerates families of input devices.                                                           |
| [GameInputDeviceEvent](./enums/gameinputdeviceevent.md)                         | Enumerates the device events reported to a device callback.                                     |
| [GameInputElementKind](../reference\input\gameinput\enums/gameinputelementkind.md)                         | Enumerates the element kind of a given input.                                                   |
| [GameInputFeedbackAxes](../reference\input\gameinput\enums/gameinputfeedbackaxes.md)                       | Enumerates direction types of force feedback motors available on an input device.               |
| [GameInputFeedbackEffectState](../reference\input\gameinput\enums/gameinputfeedbackeffectstate.md)         | Enumerates states of a force feedback effect.                                                   |
| [GameInputFlightStickAxes](../reference\input\gameinput\enums/gameinputflightstickaxes.md)                 | Enumerates flight stick axes.                                                                   |
| [GameInputFlightStickButtons](../reference\input\gameinput\enums/gameinputflightstickbuttons.md)           | Enumerates flight stick buttons.                                                                |
| [GameInputForceFeedbackEffectKind](../reference\input\gameinput\enums/gameinputforcefeedbackeffectkind.md) | Enumerates types of magnitude over time effects that can be applied to a force feedback effect. |
| [GameInputGamepadAxes](../reference\input\gameinput\enums/gameinputgamepadaxes.md)                         | Enumerates gamepad axes.                                                                        |
| [GameInputGamepadButtons](../reference\input\gameinput\enums/gameinputgamepadbuttons.md)                   | Enumerates gamepad buttons, including the directional pad (D-pad).                              |
| [GameInputKeyboardKind](../reference\input\gameinput\enums/gameinputkeyboardkind.md)                       | Enumerates keyboard types by key layout.                                                        |
| [GameInputKind](./enums/gameinputkind.md)                                       | Enumerates valid GameInput device types.                                                        |
| [GameInputLabel](./enums/gameinputlabel.md)                                     | Enumerates supported button labels.                                                             |
| [GameInputLightingGroups](./enums/gameinputlightinggroups.md)                   | Enumerates groups of lamps on a device that supports lighting.                                  |
| [GameInputMouseButtons](../reference\input\gameinput\enums/gameinputmousebuttons.md)                       | Enumerates mouse buttons.                                                                       |
| [GameInputMousePositions](./enums/gameInputmousepositions.md)                   | Enumerates mouse positioning modes.                                                             |
| [GameInputRacingWheelAxes](../reference\input\gameinput\enums/gameinputracingwheelaxes.md)                 | Enumerates axes on a racing wheel.                                                              |
| [GameInputRacingWheelButtons](../reference\input\gameinput\enums/gameinputracingwheelbuttons.md)           | Enumerates buttons on a racing wheel.                                                           |
| [GameInputRawDeviceReportKind](../reference\input\gameinput\enums/gameinputrawdevicereportkind.md)         | Enumerates kinds of raw device reports.                                                         |
| [GameInputRumbleMotors](../reference\input\gameinput\enums/gameinputrumblemotors.md)                       | Enumerates the API supported rumble motors for an input device.                                 |
| [GameInputSensorAccuracy](./enums/gameinputsensoraccuracy.md)                   | Enumerates levels of accuracy for sensors.                                                      |
| [GameInputSensorsKind](../reference\input\gameinput\enums/gameinputsensorskind.md)                         | Enumerates valid GameInput sensor types.                                                        |
| [GameInputSwitchKind](../reference\input\gameinput\enums/gameinputswitchkind.md)                           | Enumerates types of switches supported by an input device.                                      |
| [GameInputSwitchPosition](../reference\input\gameinput\enums/gameinputswitchposition.md)                   | Enumerates positions of a switch on an input device.                                            |
| [GameInputSystemButtons](../reference\input\gameinput\enums/gameinputsystembuttons.md)                     | Enumerates buttons used for controlling the system.                                             |
| [GameInputTouchSurfaceType](./enums/gameinputtouchsurfacetype.md)               | Enumerates kinds of touch surfaces.                                                             |

## Constants

| Constant | Value | Description |
| --- | --- | --- |
| `GAMEINPUT_LIGHTING_GROUP_ORDER_INDEX_ALL` | `0xFFFFFFFF` | Selects every lamp in the lighting group passed to [IGameInputDevice::SetLightingColor](./interfaces/igameinputdevice/methods/igameinputdevice_setlightingcolor.md). |

## Service interfaces

The GameInput service also exposes COM interfaces for trusted system components. These aren't part of the GameInput API. For more information, see [GameInput service interfaces](./gameinput_service_interfaces.md).

## Removed Members

The following members were present in older API versions but have been removed from the current API. For full documentation on each removed member, see [Deprecated GameInput API members](./deprecated/gameinput_deprecated_members.md).

### Removed Interfaces

No interfaces have been permanently removed. `IGameInputRawDeviceReport` was absent in v1 and v2 but has been re-introduced in the current API.

### Removed Functions

| Function | Last version | Description |
| --- | --- | --- |
| [GameInputGuideButtonCallback](../reference\input\gameinput\deprecated\functions/gameinputguidebuttoncallback.md) | v0 | Title-defined callback for Guide button events. Replaced by `GameInputSystemButtonCallback`. |
| [GameInputKeyboardLayoutCallback](../reference\input\gameinput\deprecated\functions/gameinputkeyboardlayoutcallback.md) | v3 | Title-defined callback for keyboard layout change events. Replaced by the `GameInputDeviceEventKeyboardLayoutUpdated` device event. |
| [GameInputSystemButtonCallback](../reference\input\gameinput\deprecated\functions/gameinputsystembuttoncallback.md) | v3 | Title-defined callback for Guide or Share button events. Replaced by `IGameInputReading::GetSystemButtonState`. |

### Removed Structures

| Structure | Last version | Description |
| --- | --- | --- |
| [GameInputBatteryState](../reference\input\gameinput\deprecated\structs/gameinputbatterystate.md) | v0 | Described the battery state of an input device. |
| [GameInputControllerAxisInfo](../reference\input\gameinput\deprecated\structs/gameinputcontrolleraxisinfo.md) | v2 | Described an axis on an input device. Superseded by fields in `GameInputControllerInfo`. |
| [GameInputControllerButtonInfo](../reference\input\gameinput\deprecated\structs/gameinputcontrollerbuttoninfo.md) | v2 | Described a button on an input device. Superseded by fields in `GameInputControllerInfo`. |
| [GameInputControllerInfo](../reference\input\gameinput\deprecated\structs/gameinputcontrollerinfo.md) | v3 | Described the axes, buttons, and switches of a controller. Replaced by `IGameInputDevice` getters such as `GetControllerAxisLabels`. |
| [GameInputDeviceInfo](../reference\input\gameinput\deprecated\structs/gameinputdeviceinfo.md) | v3 | Contained comprehensive information about an input device. Replaced by individual `IGameInputDevice` getters. |
| [GameInputHapticFeedbackMotorInfo](../reference\input\gameinput\deprecated\structs/gameinputhapticfeedbackmotorinfo.md) | v0 | Described a haptic feedback motor. Superseded by `GameInputHapticInfo`. |
| [GameInputHapticFeedbackParams](./deprecated/structs/gameinputhapticfeedbackparams.md) | v0 | Described a haptic feedback effect. |
| [GameInputHapticWaveformInfo](../reference\input\gameinput\deprecated\structs/gameinputhapticwaveforminfo.md) | v0 | Described characteristics of a haptic feedback effect. |
| [GameInputMotionInfo](../reference\input\gameinput\deprecated\structs/gameinputmotioninfo.md) | v0 | Described measurable properties for a motion-enabled input device. |
| [GameInputMotionState](../reference\input\gameinput\deprecated\structs/gameinputmotionstate.md) | v0 | Described the state of motion input. |
| [GameInputRawDeviceItemCollectionInfo](../reference\input\gameinput\deprecated\structs/gameinputrawdeviceitemcollectioninfo.md) | v0 | Described a collection of raw device items. |
| [GameInputRawDeviceReportItemInfo](../reference\input\gameinput\deprecated\structs/gameinputrawdevicereportiteminfo.md) | v0 | Described a raw device report item. |
| [GameInputString](./deprecated/structs/gameinputstring.md) | v0 | Described a string containing information about an input device. |
| [GameInputTouchSensorInfo](../reference\input\gameinput\deprecated\structs/gameinputtouchsensorinfo.md) | v0 | Described a touch sensor for an input device. |
| [GameInputTouchState](../reference\input\gameinput\deprecated\structs/gameinputtouchstate.md) | v0 | Described the state of a touch input device. |
| [GameInputUiNavigationInfo](../reference\input\gameinput\deprecated\structs/gameinputuinavigationinfo.md) | v2 | Specified the labels of navigation buttons in the UI. |
| [GameInputUiNavigationState](../reference\input\gameinput\deprecated\structs/gameinputuinavigationstate.md) | v2 | Provided the current status of UI navigation input. |

### Removed Enumerations

| Enumeration | Last version | Description |
| --- | --- | --- |
| [GameInputBatteryStatus](../reference\input\gameinput\deprecated\enums/gameinputbatterystatus.md) | v0 | Enumerated battery states for an input device. |
| [GameInputDeviceCapabilities](../reference\input\gameinput\deprecated\enums/gameinputdevicecapabilities.md) | v0 | Enumerated certain capabilities of an input device. |
| [GameInputDeviceStatus](../reference\input\gameinput\deprecated\enums/gameinputdevicestatus.md) | v3 | Enumerated the states that an input device can be in. Replaced by `GameInputDeviceEvent` and `IGameInputDevice::IsConnected`. |
| [GameInputEnumerationKind](../reference\input\gameinput\deprecated\enums/gameinputenumerationkind.md) | v3 | Enumerated types of behavior for enumerating input devices. Device enumeration is always asynchronous in v4. |
| [GameInputFocusPolicy](../reference\input\gameinput\deprecated\enums/gameinputfocuspolicy.md) | v3 | Enumerated focus policies. Replaced by `IGameInput::EnableBackgroundInput`. |
| [GameInputLocation](./deprecated/enums/gameinputlocation.md) | v0 | Enumerated the parts of an input device. |
| [GameInputMotionAccuracy](./deprecated/enums/gameinputmotionaccuracy.md) | v0 | Enumerated levels of accuracy for motion sensors. |
| [GameInputRawDeviceItemCollectionKind](../reference\input\gameinput\deprecated\enums/gameinputrawdeviceitemcollectionkind.md) | v0 | Enumerated types of collections of raw device items. |
| [GameInputRawDevicePhysicalUnitKind](../reference\input\gameinput\deprecated\enums/gameinputrawdevicephysicalunitkind.md) | v0 | Enumerated physical units associated with device input. |
| [GameInputRawDeviceReportItemFlags](./deprecated/enums/gameinputrawdevicereportitemflags.md) | v0 | Enumerated types of raw device-report items. |
| [GameInputTouchShape](./deprecated/enums/gameinputtouchshape.md) | v0 | Enumerated shapes of a touch sensor. |
| [GameInputUiNavigationButtons](../reference\input\gameinput\deprecated\enums/gameinputuinavigationbuttons.md) | v2 | Enumerated UI navigation buttons. |

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Added `GameInputColor`, `GameInputTouchContact`, `GameInputTouchSurfaceInfo` structs. Added `GameInputDeviceEvent`, `GameInputLightingGroups`, `GameInputTouchSurfaceType` enums and the `GAMEINPUT_LIGHTING_GROUP_ORDER_INDEX_ALL` constant. Replaced `GameInputDeviceInfo` and `IGameInputDevice::GetDeviceInfo` with individual `IGameInputDevice` getters. Added device lighting, touch, and XInput index support. `GameInputDeviceCallback` now receives a `GameInputDeviceEvent`. Removed `GameInputControllerInfo`, `GameInputDeviceInfo` structs. Removed `GameInputDeviceStatus`, `GameInputEnumerationKind`, `GameInputFocusPolicy` enums. Removed `GameInputKeyboardLayoutCallback`, `GameInputSystemButtonCallback` callbacks. Re-introduced `IGameInputDevice::GetRawDeviceFeature` and `IGameInputDevice::SetRawDeviceFeature` (absent since v1). |
| **v3** | Added `IGameInputMapper` interface. Re-introduced `IGameInputRawDeviceReport` interface (was absent in v1/v2). Added `GameInputAxisMapping`, `GameInputButtonMapping`, `GameInputControllerInfo`, `GameInputHapticInfo` structs. Re-introduced `GameInputRawDeviceReportInfo` struct and `GameInputRawDeviceReportKind` enum (absent in v1/v2). Re-introduced `GameInputVersion` struct (absent in v1/v2). Added `GameInputElementKind`, `GameInputFlightStickAxes`, `GameInputGamepadAxes`, `GameInputRacingWheelAxes` enums. Removed `GameInputControllerAxisInfo`, `GameInputControllerButtonInfo`, `GameInputUiNavigationInfo`, `GameInputUiNavigationState` structs. Removed `GameInputUiNavigationButtons` enum. |
| **v2** | Added `GameInputSensorsInfo`, `GameInputSensorsState` structs. Added `GameInputSensorsKind`, `GameInputSensorAccuracy` enums. Added `IGameInputDevice::DirectInputEscape`, `IGameInputDevice::GetHapticInfo`. Added `IGameInputReading::GetSensorsState`. Re-introduced `GameInputVersion` struct (was absent in v1). |
| **v1** | Removed `IGameInputRawDeviceReport` interface, `GameInputRawDeviceReportInfo` struct, `GameInputRawDeviceReportKind` enum. Removed `GameInputVersion` struct. Added `GameInputMousePositions` enum. Removed v0-only unimplemented haptics, motion, and touch types (`GameInputBatteryState`, `GameInputHapticFeedbackMotorInfo`, `GameInputHapticFeedbackParams`, `GameInputHapticWaveformInfo`, `GameInputMotionInfo`, `GameInputMotionState`, `GameInputTouchSensorInfo`, `GameInputTouchState`, `GameInputString`, `GameInputRawDeviceItemCollectionInfo`, `GameInputRawDeviceReportItemInfo`). |
| **v0** | Introduced. |

## Conceptual documentation

- [Input overview](../features\common\input\overviews/input-overview.md)
- [Input fundamentals](../../../features/common/input/overviews/input-fundamentals.md)
- [Input devices](../../../features/common/input/overviews/input-devices.md)
- [GameInput API versioning](../../../features/common/input/overviews/input-versioning.md)
- [Sideloading GameInput](../../../features/common/input/overviews/input-agility-redistributable.md)

## See also

[Input API reference](../reference\input/gc-reference-input-toc.md)




