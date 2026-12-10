---
author: AlexYatskov
description: Gets the number of raw input reports that the device defines.
edited: 10/21/2026
kindex: GetInputReportCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetInputReportCount
---

# IGameInputDevice::GetInputReportCount

Gets the number of raw input reports that the device defines.

## Syntax

```cpp
uint32_t GetInputReportCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of input reports that the device defines, or 0 if the device has no input reports or doesn't expose raw reports.

## Remarks

Input reports are the raw reports that a device sends to the system. When the value returned by [GetSupportedInput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) includes `GameInputKindRawDeviceReport`, readings from the device carry the raw input report, which you can retrieve by calling [IGameInputReading::GetRawReport](../../igameinputreading/methods/igameinputreading_getrawreport.md).

Use the returned value to size the array that you pass to [GetInputReportInfo](./igameinputdevice_getinputreportinfo.md). The number of input reports doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `inputReportCount` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetInputReportInfo](./igameinputdevice_getinputreportinfo.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[IGameInputReading::GetRawReport](../../igameinputreading/methods/igameinputreading_getrawreport.md)  
[Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



