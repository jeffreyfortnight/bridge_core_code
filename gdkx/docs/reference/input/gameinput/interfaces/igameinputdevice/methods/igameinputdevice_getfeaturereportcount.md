---
author: AlexYatskov
description: Gets the number of raw feature reports that the device defines.
edited: 10/21/2026
kindex: GetFeatureReportCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetFeatureReportCount
---

# IGameInputDevice::GetFeatureReportCount

Gets the number of raw feature reports that the device defines.

## Syntax

```cpp
uint32_t GetFeatureReportCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of feature reports that the device defines, or 0 if the device has no feature reports or doesn't expose raw reports.

## Remarks

Feature reports are raw reports that carry device configuration or status data and that an application reads or writes on demand. Read a feature report by calling [GetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). To write one, create a report by calling [CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) with the report ID and `GameInputRawFeatureReport`, fill it with [IGameInputRawDeviceReport::SetRawData](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_setrawdata.md), and pass it to [SetRawDeviceFeature](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). Feature reports are currently exposed for HID devices.

Use the returned value to size the array that you pass to [GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). The number of feature reports doesn't change while the device is connected.

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetFeatureReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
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



