---
ms.author: alyatsko
author: AlexYatskov
description: Describes the properties of a flight stick.
edited: 10/21/2026
kindex: GameInputFlightStickInfo
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputFlightStickInfo
---

# GameInputFlightStickInfo

Describes the properties of a flight stick.

<a id="syntaxSection"></a>

## Syntax

```cpp
struct GameInputFlightStickInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel firePrimaryButtonLabel;
    GameInputLabel fireSecondaryButtonLabel;
    GameInputLabel hatSwitchUpLabel;
    GameInputLabel hatSwitchDownLabel;
    GameInputLabel hatSwitchLeftLabel;
    GameInputLabel hatSwitchRightLabel;
    GameInputLabel aButtonLabel;
    GameInputLabel bButtonLabel;
    GameInputLabel xButtonLabel;
    GameInputLabel yButtonLabel;
    GameInputLabel leftShoulderButtonLabel;
    GameInputLabel rightShoulderButtonLabel;
    GameInputLabel rollLabel;
    GameInputLabel pitchLabel;
    GameInputLabel yawLabel;
    GameInputLabel throttleLabel;
    uint32_t       extraButtonCount;
    uint32_t       extraAxisCount;
};
```

<a id="membersSection"></a>

### Members

*menuButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for Menu button.

*viewButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for View button.

*firePrimaryButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for primary fire button.

*fireSecondaryButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for secondary fire button.

*hatSwitchUpLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for up input from hat switch.

*hatSwitchDownLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for down input from hat switch.

*hatSwitchLeftLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for left input from hat switch.

*hatSwitchRightLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for right input from hat switch.

*aButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for **A** button.

*bButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for **B** button.

*xButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for **X** button.

*yButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for **Y** button.

*leftShoulderButtonLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for left shoulder button.

*rightShoulderButtonLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for right shoulder button.

*rollLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the roll axis.

*pitchLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the pitch axis.

*yawLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the yaw axis.

*throttleLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the throttle axis.

*extraButtonCount*\
Type: uint32_t

The number of device buttons that are not mapped to flight stick buttons.

*extraAxisCount*\
Type: uint32_t

The number of device axes that are not mapped to flight stick axes.


<a id="remarksSection"></a>

## Remarks

This structure is returned by the [IGameInputDevice::GetFlightStickInfo](../interfaces/igameinputdevice/methods/igameinputdevice_getflightstickinfo.md) method. In GameInput v3 and earlier, it was a member of the [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

For more information, see [GameInput devices](../features\common\input\overviews/input-devices.md).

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
| **v4** | **Added** axis labels `rollLabel`, `pitchLabel`, `yawLabel`, and `throttleLabel`. |
| **v3** | Removed `hatSwitchKind`. **Added** 4 hat direction button labels (`hatSwitchUpLabel`, `hatSwitchDownLabel`, `hatSwitchLeftLabel`, `hatSwitchRightLabel`), 4 face button labels (`aButtonLabel`, `bButtonLabel`, `xButtonLabel`, `yButtonLabel`), `extraButtonCount`, `extraAxisCount`. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v3

```cpp
struct GameInputFlightStickInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel firePrimaryButtonLabel;
    GameInputLabel fireSecondaryButtonLabel;
    GameInputLabel hatSwitchUpLabel;
    GameInputLabel hatSwitchDownLabel;
    GameInputLabel hatSwitchLeftLabel;
    GameInputLabel hatSwitchRightLabel;
    GameInputLabel aButtonLabel;
    GameInputLabel bButtonLabel;
    GameInputLabel xButtonLabel;
    GameInputLabel yButtonLabel;
    GameInputLabel leftShoulderButtonLabel;
    GameInputLabel rightShoulderButtonLabel;
    uint32_t       extraButtonCount;
    uint32_t       extraAxisCount;
};
```

### v0, v1, v2

```cpp
struct GameInputFlightStickInfo
{
    GameInputLabel      menuButtonLabel;
    GameInputLabel      viewButtonLabel;
    GameInputLabel      firePrimaryButtonLabel;
    GameInputLabel      fireSecondaryButtonLabel;
    GameInputSwitchKind hatSwitchKind;
};
```


