---
author: AlexYatskov
description: Reads a raw feature report from the device.
edited: 10/21/2026
kindex: GetRawDeviceFeature
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetRawDeviceFeature
---

# IGameInputDevice::GetRawDeviceFeature

Reads a raw feature report from the device.

## Syntax

```cpp
HRESULT GetRawDeviceFeature(
    uint32_t reportId,
    IGameInputRawDeviceReport** report
);
```

### Parameters

*reportId* &nbsp;&nbsp;\_In\_\
Type: uint32_t

ID of the feature report to read. Must match the `id` member of one of the reports returned by [GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

*report* &nbsp;&nbsp;\_COM\_Outptr\_\
Type: [IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)**

Receives a new `IGameInputRawDeviceReport` object that contains the feature report data read from the device. Set to `nullptr` on failure.

### Return value

Type: HRESULT

Returns `S_OK` on success. Returns `E_NOTFOUND` if the device doesn't define a feature report with the specified ID, and `GAMEINPUT_E_AGGREGATE_OPERATION_NOT_SUPPORTED` if the device is an aggregate device. Returns other error codes if the report can't be read from the device.

## Remarks

The `GetRawDeviceFeature` method requests the current contents of a feature report from the device and returns them in a new [IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md) object. The `kind` member of the report's [GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md) is `GameInputRawFeatureReport`, and its data size matches the `size` member of the corresponding element returned by [GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). Read the data by calling [GetRawDataSize](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_getrawdatasize.md) and [IGameInputRawDeviceReport::GetRawData](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_getrawdata.md).

Use [GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) and [GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) to discover which feature reports a device defines. Feature reports are currently exposed for HID devices. For HID devices, the first byte of the report data is the report ID.

Unlike the other raw report methods, `GetRawDeviceFeature` waits for the device to reply before it returns, so avoid calling it on time-critical threads such as your render or input-polling thread.

```cpp
Microsoft::WRL::ComPtr<IGameInputRawDeviceReport> report;
if (SUCCEEDED(device->GetRawDeviceFeature(reportId, &report)))
{
    std::vector<uint8_t> data(report->GetRawDataSize());
    data.resize(report->GetRawData(data.size(), data.data()));
    // Parse the device-specific feature report data...
}
```

For intermediate and advanced use cases of the GameInput API, see [Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[SetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GetFeatureReportCount](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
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

In GameInput v0, this method was declared with the same signature but wasn't implemented. For more information, see [IGameInputDevice::GetRawDeviceFeature (Deprecated)](igameinputdevice_getrawdevicefeature.md#appendix-previous-versions).



