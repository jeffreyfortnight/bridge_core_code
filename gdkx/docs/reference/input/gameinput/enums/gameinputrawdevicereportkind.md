---
ms.author: alyatsko
author: AlexYatskov
description: Enumerates types of raw device reports.
edited: 10/21/2026
kindex: GameInputRawDeviceReportKind
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputRawDeviceReportKind
---

# GameInputRawDeviceReportKind

Enumerates types of raw device reports.

<a id="syntaxSection"></a>

## Syntax

```cpp
enum GameInputRawDeviceReportKind
{
    GameInputRawInputReport   = 0,
    GameInputRawOutputReport  = 1,
    GameInputRawFeatureReport = 2,
};
```

<a id="constantsSection"></a>

## Constants

| Constant                 | Description    |
| ---                      | ---            |
| GameInputRawInputReport  | Input report.  |
| GameInputRawOutputReport | Output report. |
| GameInputRawFeatureReport | Feature report. |

<a id="remarksSection"></a>

## Remarks

This enumeration is used in the [GameInputRawDeviceReportInfo](../structs/gameinputrawdevicereportinfo.md) structure. It is also used by the [IGameInputDevice::CreateRawDeviceReport](../interfaces/igameinputdevice/methods/igameinputdevice_createrawdevicereport.md) method.

Feature reports are read with [IGameInputDevice::GetRawDeviceFeature](../interfaces/igameinputdevice/methods/igameinputdevice_getrawdevicefeature.md) and written with [IGameInputDevice::SetRawDeviceFeature](../interfaces/igameinputdevice/methods/igameinputdevice_setrawdevicefeature.md).

For intermediate and advanced use cases of the GameInput API, see [Advanced GameInput](../features\common\input\advanced/input-advanced-topics.md) topics.

<a id="requirementsSection"></a>

## Requirements

**Header:** GameInput.h

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

<a id="seealsoSection"></a>

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[GameInput](../reference\input\gameinput/gameinput_members.md)

## Version History

| Version | Changes |
| --- | --- |
| **v4** | **Re-introduced** `GameInputRawFeatureReport` (value 2). |
| **v3** | **Re-introduced** (was present in v0, absent in v1 and v2). `GameInputRawFeatureReport` (value 2) removed; only `InputReport` and `OutputReport` remain. |
| **v1** | Not present (removed from v0 along with `IGameInputRawDeviceReport`). |
| **v0** | Introduced. |

## Appendix: Previous versions

### v3

```cpp
enum GameInputRawDeviceReportKind
{
    GameInputRawInputReport   = 0,
    GameInputRawOutputReport  = 1,
};
```

### v0

```cpp
enum GameInputRawDeviceReportKind
{
    GameInputRawInputReport   = 0,
    GameInputRawOutputReport  = 1,
    GameInputRawFeatureReport = 2,
};
```


