---
ms.author: alyatsko
author: AlexYatskov
description: Describes the properties of a racing wheel.
edited: 10/21/2026
kindex: GameInputRacingWheelInfo
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputRacingWheelInfo
---

# GameInputRacingWheelInfo

Describes the properties of a racing wheel.

<a id="syntaxSection"></a>

## Syntax

```cpp
struct GameInputRacingWheelInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel previousGearButtonLabel;
    GameInputLabel nextGearButtonLabel;
    GameInputLabel dpadUpLabel;
    GameInputLabel dpadDownLabel;
    GameInputLabel dpadLeftLabel;
    GameInputLabel dpadRightLabel;
    GameInputLabel aButtonLabel;
    GameInputLabel bButtonLabel;
    GameInputLabel xButtonLabel;
    GameInputLabel yButtonLabel;
    GameInputLabel leftThumbstickButtonLabel;
    GameInputLabel rightThumbstickButtonLabel;
    GameInputLabel steeringLabel;
    GameInputLabel throttleLabel;
    GameInputLabel brakeLabel;
    GameInputLabel clutchLabel;
    GameInputLabel handbrakeLabel;
    bool           hasClutch;
    bool           hasHandbrake;
    bool           hasPatternShifter;
    int32_t        minPatternShifterGear;
    int32_t        maxPatternShifterGear;
    float          maxWheelAngle;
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

*previousGearButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for previous-gear selector (button).

*nextGearButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for next-gear selector (button).

*dpadUpLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for D-pad up.

*dpadDownLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for D-pad down.

*dpadLeftLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for D-pad left.

*dpadRightLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for D-pad right.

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

*leftThumbstickButtonLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for left thumbstick button.

*rightThumbstickButtonLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for right thumbstick button.

*steeringLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the steering axis.

*throttleLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the throttle axis.

*brakeLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the brake axis.

*clutchLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the clutch axis.

*handbrakeLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the handbrake.

*hasClutch*<br>
Type: bool

Indicates whether the racing wheel has a clutch input.

*hasHandbrake*<br>
Type: bool

Indicates whether the racing wheel has a handbrake input.

*hasPatternShifter*<br>
Type: bool

Indicates whether the racing wheel has a pattern shifter.

*minPatternShifterGear*<br>
Type: int32_t

The lowest gear of the pattern shifter.

*maxPatternShifterGear*<br>
Type: int32_t

The highest gear of the pattern shifter.

*maxWheelAngle*<br>
Type: float

The maximum angle of the racing wheel.

*extraButtonCount*<br>
Type: uint32_t

The number of device buttons that are not mapped to racing wheel buttons.

*extraAxisCount*<br>
Type: uint32_t

The number of device axes that are not mapped to racing wheel axes.

<a id="remarksSection"></a>

## Remarks

This structure is returned by the [IGameInputDevice::GetRacingWheelInfo](../interfaces/igameinputdevice/methods/igameinputdevice_getracingwheelinfo.md) method. In GameInput v3 and earlier, it was a member of the [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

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
| **v4** | **Added** axis labels `steeringLabel`, `throttleLabel`, `brakeLabel`, `clutchLabel`, and `handbrakeLabel`. |
| **v3** | **Added** 6 button labels (`aButtonLabel`, `bButtonLabel`, `xButtonLabel`, `yButtonLabel`, `leftThumbstickButtonLabel`, `rightThumbstickButtonLabel`), `extraButtonCount`, `extraAxisCount`. |
| **v0** | Introduced. |

## Appendix: Previous versions

### v3

```cpp
struct GameInputRacingWheelInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel previousGearButtonLabel;
    GameInputLabel nextGearButtonLabel;
    GameInputLabel dpadUpLabel;
    GameInputLabel dpadDownLabel;
    GameInputLabel dpadLeftLabel;
    GameInputLabel dpadRightLabel;
    GameInputLabel aButtonLabel;
    GameInputLabel bButtonLabel;
    GameInputLabel xButtonLabel;
    GameInputLabel yButtonLabel;
    GameInputLabel leftThumbstickButtonLabel;
    GameInputLabel rightThumbstickButtonLabel;
    bool           hasClutch;
    bool           hasHandbrake;
    bool           hasPatternShifter;
    int32_t        minPatternShifterGear;
    int32_t        maxPatternShifterGear;
    float          maxWheelAngle;
    uint32_t       extraButtonCount;
    uint32_t       extraAxisCount;
};
```

### v0, v1, v2

```cpp
struct GameInputRacingWheelInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel previousGearButtonLabel;
    GameInputLabel nextGearButtonLabel;
    GameInputLabel dpadUpLabel;
    GameInputLabel dpadDownLabel;
    GameInputLabel dpadLeftLabel;
    GameInputLabel dpadRightLabel;
    bool           hasClutch;
    bool           hasHandbrake;
    bool           hasPatternShifter;
    int32_t        minPatternShifterGear;
    int32_t        maxPatternShifterGear;
    float          maxWheelAngle;
};
```


