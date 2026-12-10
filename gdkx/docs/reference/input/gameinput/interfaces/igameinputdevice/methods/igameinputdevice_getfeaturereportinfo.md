---
author: AlexYatskov
description: Retrieves descriptions of the raw feature reports that the device defines.
edited: 10/21/2026
kindex: GetFeatureReportInfo
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetFeatureReportInfo
---

# IGameInputDevice::GetFeatureReportInfo

Retrieves descriptions of the raw feature reports that the device defines.

## Syntax

```cpp
uint32_t GetFeatureReportInfo(
    uint32_t infoArrayCount,
    GameInputRawDeviceReportInfo* infoArray
);
```

### Parameters

*infoArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *infoArray*. To retrieve all feature reports, pass the value returned by [GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*infoArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(infoArrayCount, return)\
Type: [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)*

Pointer to an array that receives one structure per feature report. Can be `nullptr`, in which case nothing is written and the method returns 0.

### Return value

Type: uint32_t

The number of elements written to *infoArray*. This is the smaller of *infoArrayCount* and the number of feature reports on the device, or 0 if *infoArray* is `nullptr` or the device has no feature reports.

## Remarks

Each element is a [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md) structure whose `kind` member is `GameInputRawFeatureReport`, whose `id` member is the device-defined report ID, and whose `size` member is the size of the report data in bytes.

Call [GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to get the number of feature reports, allocate an array of that size, and then call `GetFeatureReportInfo` to fill it. If *infoArrayCount* is smaller than the number of feature reports, only the first *infoArrayCount* elements are written. The feature reports of a device don't change while the device is connected, so you can query them once and cache the result.

Use the `id` member of an element as the *reportId* parameter of [GetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to read the report, or of [CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md), together with `GameInputRawFeatureReport`, to create a report that you can send with [SetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). The `size` member gives the number of bytes of report data.

The following example shows how to retrieve the feature reports of a device.

```cpp
uint32_t reportCount = device->GetFeatureReportCount();
std::vector<GameInputRawDeviceReportInfo> reports(reportCount);
reports.resize(device->GetFeatureReportInfo(reportCount, reports.data()));

for (const GameInputRawDeviceReportInfo& report : reports)
{
    Microsoft::WRL::ComPtr<IGameInputRawDeviceReport> feature;
    if (SUCCEEDED(device->GetRawDeviceFeature(report.id, &feature)))
    {
        // Read the report data with GetRawDataSize and GetRawData.
    }
}
```

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
[GameInputRawDeviceReportKind](../../../enums/gameinputrawdevicereportkind.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[GetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[SetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



