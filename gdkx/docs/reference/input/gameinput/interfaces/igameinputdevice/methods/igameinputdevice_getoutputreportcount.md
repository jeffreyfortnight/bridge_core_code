---
author: AlexYatskov
description: Gets the number of raw output reports that the device defines.
edited: 10/21/2026
kindex: GetOutputReportCount
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputDevice::GetOutputReportCount
---

# IGameInputDevice::GetOutputReportCount

Gets the number of raw output reports that the device defines.

## Syntax

```cpp
uint32_t GetOutputReportCount();
```

### Parameters

This method has no parameters.

### Return value

Type: uint32_t

The number of output reports that the device defines, or 0 if the device has no output reports or doesn't expose raw reports.

## Remarks

Output reports are the raw reports that an application can send to a device. To send one, create a report by calling [CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md) with the report ID and `GameInputRawOutputReport`, fill it with [IGameInputRawDeviceReport::SetRawData](../../igameinputrawdevicereport/methods/igameinputrawdevicereport_setrawdata.md), and pass it to [SendRawDeviceOutput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md).

Use the returned value to size the array that you pass to [GetOutputReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md). The number of output reports doesn't change while the device is connected.

In GameInput v3 and earlier, this information was available from the `outputReportCount` member of the [GameInputDeviceInfo](../../../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../../../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GetOutputReportInfo](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[GameInputRawDeviceReportInfo](../../../structs/gameinputrawdevicereportinfo.md)  
[IGameInputRawDeviceReport](../../igameinputrawdevicereport/igameinputrawdevicereport.md)  
[CreateRawDeviceReport](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[SendRawDeviceOutput](../reference\input\gameinput\interfaces\igameinputdevice/igameinputdevice.md)  
[Advanced GameInput topics](../features\common\input\advanced/input-advanced-topics.md)  
[IGameInputDevice](./igameinputdevice_getsupportedlightinggroups.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



