---
ms.author: alyatsko
author: AlexYatskov
description: Represents an Input device.
edited: 10/21/2026
kindex: IGameInputDevice
ms.date: 10/21/2026
ms.topic: article
permissioned-type: public
title: IGameInputDevice (Interface contents)
---

# IGameInputDevice

Represents an input device. The methods in this interface allow you to identify and interact with a game input device. You can query for information about the device like its type and abilities. You may also activate some device specific hardware like haptic feedback, force feedback, and lighting.

## Syntax

```cpp
class IGameInputDevice : public IUnknown
```

## Methods

| Method | Description |
| --- | --- |
| [GetVendorId](./methods/igameinputdevice_getvendorid.md) | Gets the USB vendor ID of the device. |
| [GetProductId](./methods/igameinputdevice_getproductid.md) | Gets the USB product ID of the device. |
| [GetRevisionNumber](./methods/igameinputdevice_getrevisionnumber.md) | Gets the revision number of the device. |
| [GetUsage](./methods/igameinputdevice_getusage.md) | Gets the primary HID usage of the device. |
| [GetHardwareVersion](./methods/igameinputdevice_gethardwareversion.md) | Gets the hardware version of the device. |
| [GetFirmwareVersion](./methods/igameinputdevice_getfirmwareversion.md) | Gets the firmware version of the device. |
| [GetDeviceId](./methods/igameinputdevice_getdeviceid.md) | Gets the application-local identifier of the device. |
| [GetDeviceRootId](./methods/igameinputdevice_getdevicerootid.md) | Gets the application-local identifier of the root device. |
| [GetDeviceFamily](./methods/igameinputdevice_getdevicefamily.md) | Gets the family of the device. |
| [GetSupportedInput](./methods/igameinputdevice_getsupportedinput.md) | Gets the kinds of input that the device supports. |
| [GetSupportedRumbleMotors](./methods/igameinputdevice_getsupportedrumblemotors.md) | Gets the rumble motors that the device supports. |
| [GetSupportedSystemButtons](./methods/igameinputdevice_getsupportedsystembuttons.md) | Gets the system buttons that the device supports. |
| [GetSupportedLightingGroups](./methods/igameinputdevice_getsupportedlightinggroups.md) | Gets the lighting groups that the device supports. |
| [GetSupportedLightingGroupSize](./methods/igameinputdevice_getsupportedlightinggroupsize.md) | Gets the number of lamps in a selection of lighting groups. |
| [GetContainerId](./methods/igameinputdevice_getcontainerid.md) | Gets the container ID of the device. |
| [GetDisplayName](./methods/igameinputdevice_getdisplayname.md) | Gets the display name of the device. |
| [GetPnpPath](./methods/igameinputdevice_getpnppath.md) | Gets the Plug and Play path of the device. |
| [GetXInputDeviceIndex](./methods/igameinputdevice_getxinputdeviceindex.md) | Gets the XInput user index assigned to the device. |
| [GetKeyboardInfo](./methods/igameinputdevice_getkeyboardinfo.md) | Gets the keyboard properties of the device. |
| [GetMouseInfo](./methods/igameinputdevice_getmouseinfo.md) | Gets the mouse properties of the device. |
| [GetSensorsInfo](./methods/igameinputdevice_getsensorsinfo.md) | Gets the sensor properties of the device. |
| [GetControllerAxisCount](./methods/igameinputdevice_getcontrolleraxiscount.md) | Gets the number of controller axes on the device. |
| [GetControllerAxisLabels](./methods/igameinputdevice_getcontrolleraxislabels.md) | Gets the labels of the controller axes on the device. |
| [GetControllerButtonCount](./methods/igameinputdevice_getcontrollerbuttoncount.md) | Gets the number of controller buttons on the device. |
| [GetControllerButtonLabels](./methods/igameinputdevice_getcontrollerbuttonlabels.md) | Gets the labels of the controller buttons on the device. |
| [GetControllerSwitchCount](./methods/igameinputdevice_getcontrollerswitchcount.md) | Gets the number of controller switches on the device. |
| [GetControllerSwitchInfo](./methods/igameinputdevice_getcontrollerswitchinfo.md) | Gets information about the controller switches on the device. |
| [GetArcadeStickInfo](./methods/igameinputdevice_getarcadestickinfo.md) | Gets the arcade stick properties of the device. |
| [GetFlightStickInfo](./methods/igameinputdevice_getflightstickinfo.md) | Gets the flight stick properties of the device. |
| [GetGamepadInfo](./methods/igameinputdevice_getgamepadinfo.md) | Gets the gamepad properties of the device. |
| [GetRacingWheelInfo](./methods/igameinputdevice_getracingwheelinfo.md) | Gets the racing wheel properties of the device. |
| [GetForceFeedbackMotorCount](./methods/igameinputdevice_getforcefeedbackmotorcount.md) | Gets the number of force feedback motors on the device. |
| [GetForceFeedbackMotorInfo](./methods/igameinputdevice_getforcefeedbackmotorinfo.md) | Gets information about the force feedback motors on the device. |
| [GetInputReportCount](./methods/igameinputdevice_getinputreportcount.md) | Gets the number of raw input reports that the device supports. |
| [GetInputReportInfo](./methods/igameinputdevice_getinputreportinfo.md) | Gets information about the raw input reports that the device supports. |
| [GetOutputReportCount](./methods/igameinputdevice_getoutputreportcount.md) | Gets the number of raw output reports that the device supports. |
| [GetOutputReportInfo](./methods/igameinputdevice_getoutputreportinfo.md) | Gets information about the raw output reports that the device supports. |
| [GetFeatureReportCount](./methods/igameinputdevice_getfeaturereportcount.md) | Gets the number of raw feature reports that the device supports. |
| [GetFeatureReportInfo](./methods/igameinputdevice_getfeaturereportinfo.md) | Gets information about the raw feature reports that the device supports. |
| [GetHapticInfo](./methods/igameinputdevice_gethapticinfo.md) | Provides dynamic information about the complete haptic properties and capabilities of an input device. |
| [IsConnected](./methods/igameinputdevice_isconnected.md) | Indicates whether the device is currently connected. |
| [CreateForceFeedbackEffect](./methods/igameinputdevice_createforcefeedbackeffect.md) | Utilizes the IGameInputForceFeedbackEffect interface to track the force feedback effect on a motor. |
| [IsForceFeedbackMotorPoweredOn](./methods/igameinputdevice_isforcefeedbackmotorpoweredon.md) | Shows whether a specific force feedback motor is powered on. |
| [SetForceFeedbackMotorGain](./methods/igameinputdevice_setforcefeedbackmotorgain.md) | Sets a global attenuation factor for all loaded effects on a motor. |
| [SetRumbleState](./methods/igameinputdevice_setrumblestate.md) | Adjusts the desired intensities of the four rumble motors on the device. |
| [DirectInputEscape](./methods/igameinputdevice_directinputescape.md) | Sends a hardware-specific command to the force-feedback driver. |
| [CreateInputMapper](./methods/igameinputdevice_createinputmapper.md) | Creates a IGameInputMapper interface that provides the mapping information for a given input element in a input kind. |
| [GetExtraAxisCount](./methods/igameinputdevice_getextraaxiscount.md) | Gets the number of extra axes, or non-mapped axes, present in the device for a given input kind. |
| [GetExtraButtonCount](./methods/igameinputdevice_getextrabuttoncount.md) | Gets the number of extra buttons, or non-supported buttons, present in the device for a given input kind. |
| [GetExtraAxisIndexes](./methods/igameinputdevice_getextraaxisindexes.md) | Gets the controller axis indexes of the extra axes on the device for a given input kind. |
| [GetExtraButtonIndexes](./methods/igameinputdevice_getextrabuttonindexes.md) | Gets the controller button indexes of the extra buttons on the device for a given input kind. |
| [CreateRawDeviceReport](./methods/igameinputdevice_createrawdevicereport.md) | Creates a new buffer represented by an IGameInputRawDeviceReport instance. |
| [GetRawDeviceFeature](./methods/igameinputdevice_getrawdevicefeature.md) | Reads a raw feature report from the device. |
| [SetRawDeviceFeature](./methods/igameinputdevice_setrawdevicefeature.md) | Sends a raw feature report to the device. |
| [SendRawDeviceOutput](./methods/igameinputdevice_sendrawdeviceoutput.md) | Sends raw data to the device. |
| [SetLightingColor](./methods/igameinputdevice_setlightingcolor.md) | Stages a color for a selection of lamps on the device. |
| [ApplyLightingColors](./methods/igameinputdevice_applylightingcolors.md) | Sends all staged lighting colors to the device. |
| [ApplyLightingSystemDefault](./methods/igameinputdevice_applylightingsystemdefault.md) | Discards staged lighting colors and returns the lamps to their default behavior. |
| [GetTouchSurfaceCount](./methods/igameinputdevice_gettouchsurfacecount.md) | Gets the number of touch surfaces on the device. |
| [GetTouchSurfaceInfo](./methods/igameinputdevice_gettouchsurfaceinfo.md) | Gets information about a touch surface on the device. |

## Remarks

Starting with GameInput v4, the properties of a device are exposed through individual getter methods (such as `GetVendorId`, `GetDisplayName`, and `GetGamepadInfo`) instead of the `GameInputDeviceInfo` structure. Most properties are static for the lifetime of the device. Properties that can change, such as the keyboard layout, haptic information, and XInput index, are signaled through the `GameInputDeviceEvent` values passed to a [GameInputDeviceCallback](../../functions/gameinputdevicecallback.md).

The `IGameInputDevice` interface gives applications access to rich information about an input device's properties, capabilities, and current state. It also provides access to advanced functionality, such as force feedback and haptic feedback. Many applications never need to call the methods on this interface, and only use `IGameInputDevice` instances as simple device identifiers for filtering readings from the input stream.

Like `IGameInputReading` instances, every `IGameInputDevice` instance is a singleton; retrieving the same device multiple times simply increments the reference count on the underlying object. Therefore, `IGameInputDevice` instances can be compared for reference equality.

Applications may continue to hold references to an `IGameInputDevice` instance (intentionally or unintentionally) after the underlying device has been disconnected from the system. The `IGameInputDevice` instance remains valid, since the application cannot be forced to release its reference to the interface, but the underlying object enters a zombie state.

When in a zombie state, any methods on the `IGameInputDevice` interface that return static configuration information or device state information remain callable (in general, the Get* methods). However, any methods that would modify device state, or in some way require the device to be connected, return a failure `HRESULT` indicating that the device is no longer connected. If the same physical device is later reconnected to the system, the zombie device object is resurrected and all methods on the `IGameInputDevice` instance become functional again.

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Input API Overview](../features\common\input\overviews/input-overview.md)<br>
[GameInput](../reference\input\gameinput/gameinput_members.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Replaced `GetDeviceInfo` with individual getters: `GetVendorId`, `GetProductId`, `GetRevisionNumber`, `GetUsage`, `GetHardwareVersion`, `GetFirmwareVersion`, `GetDeviceId`, `GetDeviceRootId`, `GetDeviceFamily`, `GetSupportedInput`, `GetSupportedRumbleMotors`, `GetSupportedSystemButtons`, `GetContainerId`, `GetDisplayName`, `GetPnpPath`, `GetKeyboardInfo`, `GetMouseInfo`, `GetSensorsInfo`, `GetControllerAxisCount`, `GetControllerAxisLabels`, `GetControllerButtonCount`, `GetControllerButtonLabels`, `GetControllerSwitchCount`, `GetControllerSwitchInfo`, `GetArcadeStickInfo`, `GetFlightStickInfo`, `GetGamepadInfo`, `GetRacingWheelInfo`, `GetForceFeedbackMotorCount`, `GetForceFeedbackMotorInfo`, `GetInputReportCount`, `GetInputReportInfo`, `GetOutputReportCount`, `GetOutputReportInfo`, `GetFeatureReportCount`, `GetFeatureReportInfo`. Replaced `GetDeviceStatus` with `IsConnected`. Added `GetXInputDeviceIndex`, `GetSupportedLightingGroups`, `GetSupportedLightingGroupSize`, `SetLightingColor`, `ApplyLightingColors`, `ApplyLightingSystemDefault`, `GetTouchSurfaceCount`, `GetTouchSurfaceInfo`. Re-introduced `GetRawDeviceFeature`, `SetRawDeviceFeature`. |
| **v3** | Added `CreateInputMapper`, `CreateRawDeviceReport`, `GetExtraAxisCount`, `GetExtraAxisIndexes`, `GetExtraButtonCount`, `GetExtraButtonIndexes`, `SendRawDeviceOutput`. |
| **v2** | Added `DirectInputEscape`, `GetHapticInfo`. |
| **v1** | Removed `AcquireExclusiveRawDeviceAccess`, `CreateRawDeviceReport`, `ExecuteRawDeviceIoControl`, `GetBatteryState`, `GetRawDeviceFeature`, `PowerOff`, `ReleaseExclusiveRawDeviceAccess`, `SendInputSynchronizationHint`, `SetHapticMotorState`, `SetInputSynchronizationState`, `SetRawDeviceFeature`. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v0

In addition to all methods present in v1 (listed below), the following methods existed in v0 and were removed in v1:

| Method | Description |
| --- | --- |
| AcquireExclusiveRawDeviceAccess | Acquires exclusive access to the device's raw input stream. |
| CreateRawDeviceReport | Creates a raw device report buffer. Re-introduced in v3. |
| ExecuteRawDeviceIoControl | Sends a raw I/O control command to the device. |
| GetBatteryState | Retrieves the battery state of the device. |
| GetRawDeviceFeature | Retrieves a feature report from the device. |
| PowerOff | Powers off the device. |
| ReleaseExclusiveRawDeviceAccess | Releases exclusive access to the device's raw input stream. |
| SendInputSynchronizationHint | Sends a synchronization hint to the device input stream. |
| SendRawDeviceOutput | Sends raw data to the device. Re-introduced in v3. |
| SetHapticMotorState | Sets the state of a haptic motor on the device. |
| SetInputSynchronizationState | Sets the synchronization state for the device input stream. |
| SetRawDeviceFeature | Sets a feature report on the device. |

### v1

| Method | Description |
| --- | --- |
| [CreateForceFeedbackEffect](./methods/igameinputdevice_createforcefeedbackeffect.md) | Utilizes the IGameInputForceFeedbackEffect interface to track the force feedback effect on a motor. |
| [GetDeviceInfo](../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md) | Provides static information about the complete properties and capabilities of an input device. |
| [GetDeviceStatus](../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdevicestatus.md) | Gets the current status of an input device. |
| [IsForceFeedbackMotorPoweredOn](./methods/igameinputdevice_isforcefeedbackmotorpoweredon.md) | Shows whether a specific force feedback motor is powered on. |
| [SetForceFeedbackMotorGain](./methods/igameinputdevice_setforcefeedbackmotorgain.md) | Sets a global attenuation factor for all loaded effects on a motor. |
| [SetRumbleState](./methods/igameinputdevice_setrumblestate.md) | Adjusts the desired intensities of the four rumble motors on the device. |

### v2

All methods from v1, plus:

| Method | Description |
| --- | --- |
| [DirectInputEscape](./methods/igameinputdevice_directinputescape.md) | Sends a hardware-specific command to the force-feedback driver. |
| [GetHapticInfo](./methods/igameinputdevice_gethapticinfo.md) | Provides dynamic information about the complete haptic properties and capabilities of an input device. |

### v3

All methods from v2, plus:

| Method | Description |
| --- | --- |
| [CreateInputMapper](./methods/igameinputdevice_createinputmapper.md) | Creates a IGameInputMapper interface that provides the mapping information for a given input element in a input kind. |
| [CreateRawDeviceReport](./methods/igameinputdevice_createrawdevicereport.md) | Creates a new buffer represented by an IGameInputRawDeviceReport instance. |
| [GetExtraAxisCount](./methods/igameinputdevice_getextraaxiscount.md) | Gets the number of extra axes, or non-mapped axes, present in the device for a given input kind. |
| [GetExtraAxisIndexes](./methods/igameinputdevice_getextraaxisindexes.md) | Gets the controller axis indexes of the extra axes on the device for a given input kind. |
| [GetExtraButtonCount](./methods/igameinputdevice_getextrabuttoncount.md) | Gets the number of extra buttons, or non-supported buttons, present in the device for a given input kind. |
| [GetExtraButtonIndexes](./methods/igameinputdevice_getextrabuttonindexes.md) | Gets the controller button indexes of the extra buttons on the device for a given input kind. |
| [SendRawDeviceOutput](./methods/igameinputdevice_sendrawdeviceoutput.md) | Sends raw data to the device. |

`GetDeviceInfo` and `GetDeviceStatus` were removed in v4.



