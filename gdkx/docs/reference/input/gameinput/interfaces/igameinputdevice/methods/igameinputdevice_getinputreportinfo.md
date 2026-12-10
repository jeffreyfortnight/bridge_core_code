---
author: AlexYatskov
description: Retrieves descriptions of the raw input reports that the device defines.
edited: 10/21/2026
kindex: GetInputReportInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetInputReportInfo
---

# IGameInputDevice::GetInputReportInfo

Retrieves descriptions of the raw input reports that the device defines.

## Syntax

```cpp
uint32_t GetInputReportInfo(
    uint32_t infoArrayCount,
    GameInputRawDeviceReportInfo* infoArray
);
```

### Parameters

*infoArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *infoArray*. To retrieve all input reports, pass the value returned by [GetInputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*infoArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(infoArrayCount, return)\
Type: [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)*

Pointer to an array that receives one structure per input report. Can be `nullptr`, in which case nothing is written and the method returns 0.

### Return value

Type: uint32_t

The number of elements written to *infoArray*. This is the smaller of *infoArrayCount* and the number of input reports on the device, or 0 if *infoArray* is `nullptr` or the device has no input reports.

## Remarks

Each element is a [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md) structure whose `kind` member is `GameInputRawInputReport`, whose `id` member is the device-defined report ID, and whose `size` member is the size of the report data in bytes.

Call [GetInputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to get the number of input reports, allocate an array of that size, and then call `GetInputReportInfo` to fill it. If *infoArrayCount* is smaller than the number of input reports, only the first *infoArrayCount* elements are written. The input reports of a device don't change while the device is connected, so you can query them once and cache the result.

The `id` member of each element matches the report ID returned by [IGameInputRawDeviceReport::GetReportInfo](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_getreportinfo.md) for the raw reports that [IGameInputReading::GetRawReport](../../igameinputreading/methods/igameinputreading_getrawreport.md) returns from readings of this device.

The following example shows how to retrieve the input reports of a device.

```cpp
uint32_t reportCount = device->GetInputReportCount();
std::vector<GameInputRawDeviceReportInfo> reports(reportCount);
reports.resize(device->GetInputReportInfo(reportCount, reports.data()));

for (const GameInputRawDeviceReportInfo& report : reports)
{
    // report.id identifies an input report that can arrive in readings;
    // report.size is the size of its data in bytes.
}
```

In GameInput v3 and earlier, this information was available from the `inputReportInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetInputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
[GameInputRawDeviceReportKind](../../../enums/gameinputrawdevicereportkind.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[IGameInputReading::GetRawReport](../../igameinputreading/methods/igameinputreading_getrawreport.md)  
[Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



