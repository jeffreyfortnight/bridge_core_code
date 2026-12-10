---
author: AlexYatskov
description: Sends a raw feature report to the device.
edited: 10/21/2026
kindex: SetRawDeviceFeature
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::SetRawDeviceFeature
---

# IGameInputDevice::SetRawDeviceFeature

Sends a raw feature report to the device.

## Syntax

```cpp
HRESULT SetRawDeviceFeature(
    IGameInputRawDeviceReport* report
);
```

### Parameters

*report* &nbsp;&nbsp;\_In\_\
Type: [IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)*

The feature report to send. Create it by calling [CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) with `GameInputRawFeatureReport`, and fill it by calling [IGameInputRawDeviceReport::SetRawData](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_setrawdata.md).

### Return value

Type: HRESULT

Returns `S_OK` if the report was submitted to the device. Returns `GAMEINPUT_E_AGGREGATE_OPERATION_NOT_SUPPORTED` if the device is an aggregate device, or another error code if the report can't be submitted.

## Remarks

The `SetRawDeviceFeature` method writes a feature report to the device. The report ID is taken from the report's [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md), and the payload is the data set with [IGameInputRawDeviceReport::SetRawData](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_setrawdata.md).

Use [GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to discover which feature reports a device defines and how large each one is. Feature reports are currently exposed for HID devices. For HID devices, the first byte of the report data is the report ID.

`SetRawDeviceFeature` queues the report for delivery and returns without waiting for the device to process it. A successful return value means the report was submitted, not that the device accepted it. To confirm the new state, read the report back by calling [GetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

```cpp
Microsoft::WRL::ComPtr<IGameInputRawDeviceReport> report;
if (SUCCEEDED(device->CreateRawDeviceReport(reportId, GameInputRawFeatureReport, &report)))
{
    // The first byte of a HID feature report is the report ID.
    uint8_t data[] = { static_cast<uint8_t>(reportId), 0x01, 0x00 };
    if (report->SetRawData(sizeof(data), data))
    {
        device->SetRawDeviceFeature(report.Get());
    }
}
```

For intermediate and advanced use cases of the GameInput API, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Re-introduced. |
| **v1** | Removed. |
| **v0** | Introduced (not implemented). |

<a id="appendix-previous-versions"></a>

## Appendix: Previous versions

### v0

In GameInput v0, this method was declared with the same signature but wasn't implemented. For more information, see [IGameInputDevice::SetRawDeviceFeature (Deprecated)](igameinputdevice_setrawdevicefeature.md#appendix-previous-versions).



