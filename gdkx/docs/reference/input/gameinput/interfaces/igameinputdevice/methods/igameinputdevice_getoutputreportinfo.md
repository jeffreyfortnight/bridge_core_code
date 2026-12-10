---
author: AlexYatskov
description: Retrieves descriptions of the raw output reports that the device defines.
edited: 10/21/2026
kindex: GetOutputReportInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetOutputReportInfo
---

# IGameInputDevice::GetOutputReportInfo

Retrieves descriptions of the raw output reports that the device defines.

## Syntax

```cpp
uint32_t GetOutputReportInfo(
    uint32_t infoArrayCount,
    GameInputRawDeviceReportInfo* infoArray
);
```

### Parameters

*infoArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *infoArray*. To retrieve all output reports, pass the value returned by [GetOutputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*infoArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(infoArrayCount, return)\
Type: [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)*

Pointer to an array that receives one structure per output report. Can be `nullptr`, in which case nothing is written and the method returns 0.

### Return value

Type: uint32_t

The number of elements written to *infoArray*. This is the smaller of *infoArrayCount* and the number of output reports on the device, or 0 if *infoArray* is `nullptr` or the device has no output reports.

## Remarks

Each element is a [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md) structure whose `kind` member is `GameInputRawOutputReport`, whose `id` member is the device-defined report ID, and whose `size` member is the size of the report data in bytes.

Call [GetOutputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to get the number of output reports, allocate an array of that size, and then call `GetOutputReportInfo` to fill it. If *infoArrayCount* is smaller than the number of output reports, only the first *infoArrayCount* elements are written. The output reports of a device don't change while the device is connected, so you can query them once and cache the result.

Use the `id` member of an element as the *reportId* parameter of [CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), together with `GameInputRawOutputReport`, to create an output report that you can send with [SendRawDeviceOutput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). The `size` member gives the number of bytes of report data that the device expects.

The following example shows how to retrieve the output reports of a device.

```cpp
uint32_t reportCount = device->GetOutputReportCount();
std::vector<GameInputRawDeviceReportInfo> reports(reportCount);
reports.resize(device->GetOutputReportInfo(reportCount, reports.data()));

for (const GameInputRawDeviceReportInfo& report : reports)
{
    Microsoft::WRL::ComPtr<IGameInputRawDeviceReport> output;
    if (SUCCEEDED(device->CreateRawDeviceReport(report.id, GameInputRawOutputReport, &output)))
    {
        // Fill the report with SetRawData, then send it with SendRawDeviceOutput.
    }
}
```

In GameInput v3 and earlier, this information was available from the `outputReportInfo` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetOutputReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
[GameInputRawDeviceReportKind](../../../enums/gameinputrawdevicereportkind.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[SendRawDeviceOutput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



