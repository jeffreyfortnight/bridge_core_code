---
ms.author: alyatsko
author: AlexYatskov
description: Describes the properties of an arcade stick.
edited: 10/21/2026
kindex: GameInputArcadeStickInfo
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: GameInputArcadeStickInfo
---

# GameInputArcadeStickInfo

Describes the properties of an arcade stick.

<a id="syntaxSection"></a>

## Syntax

```cpp
struct GameInputArcadeStickInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel stickUpLabel;
    GameInputLabel stickDownLabel;
    GameInputLabel stickLeftLabel;
    GameInputLabel stickRightLabel;
    GameInputLabel actionButton1Label;
    GameInputLabel actionButton2Label;
    GameInputLabel actionButton3Label;
    GameInputLabel actionButton4Label;
    GameInputLabel actionButton5Label;
    GameInputLabel actionButton6Label;
    GameInputLabel specialButton1Label;
    GameInputLabel specialButton2Label;
    GameInputLabel leftThumbstickButtonLabel;
    GameInputLabel rightThumbstickButtonLabel;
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

*stickUpLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for up input from stick.

*stickDownLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for down input from stick.

*stickLeftLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for left input from stick.

*stickRightLabel*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for right input from stick.

*actionButton1Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 1.

*actionButton2Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 2.

*actionButton3Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 3.

*actionButton4Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 4.

*actionButton5Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 5.

*actionButton6Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for action button 6.

*specialButton1Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for special button 1.

*specialButton2Label*<br>
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for special button 2.

*leftThumbstickButtonLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the left thumbstick (LSB) button.

*rightThumbstickButtonLabel*\
Type: [GameInputLabel](../enums/gameinputlabel.md)

Physical label for the right thumbstick (RSB) button.

*extraButtonCount*<br>
Type: uint32_t

The number of device buttons that are not mapped to arcade stick buttons.

*extraAxisCount*<br>
Type: uint32_t

The number of device axes that are not mapped to arcade stick axes.

<a id="remarksSection"></a>

## Remarks

This structure is returned by the [IGameInputDevice::GetArcadeStickInfo](../interfaces/igameinputdevice/methods/igameinputdevice_getarcadestickinfo.md) method. In GameInput v3 and earlier, it was a member of the [GameInputDeviceInfo](../deprecated/structs/gameinputdeviceinfo.md) structure returned by [IGameInputDevice::GetDeviceInfo](../deprecated/interfaces/igameinputdevice/methods/igameinputdevice_getdeviceinfo.md).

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
| **v4** | **Added** `leftThumbstickButtonLabel` and `rightThumbstickButtonLabel`. |
| **v3** | **Added** `extraButtonCount` (uint32_t) and `extraAxisCount` (uint32_t). |
| **v0** | Introduced. |

## Appendix: Previous versions

### v3

```cpp
struct GameInputArcadeStickInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel stickUpLabel;
    GameInputLabel stickDownLabel;
    GameInputLabel stickLeftLabel;
    GameInputLabel stickRightLabel;
    GameInputLabel actionButton1Label;
    GameInputLabel actionButton2Label;
    GameInputLabel actionButton3Label;
    GameInputLabel actionButton4Label;
    GameInputLabel actionButton5Label;
    GameInputLabel actionButton6Label;
    GameInputLabel specialButton1Label;
    GameInputLabel specialButton2Label;
    uint32_t       extraButtonCount;
    uint32_t       extraAxisCount;
};
```

### v0, v1, v2

```cpp
struct GameInputArcadeStickInfo
{
    GameInputLabel menuButtonLabel;
    GameInputLabel viewButtonLabel;
    GameInputLabel stickUpLabel;
    GameInputLabel stickDownLabel;
    GameInputLabel stickLeftLabel;
    GameInputLabel stickRightLabel;
    GameInputLabel actionButton1Label;
    GameInputLabel actionButton2Label;
    GameInputLabel actionButton3Label;
    GameInputLabel actionButton4Label;
    GameInputLabel actionButton5Label;
    GameInputLabel actionButton6Label;
    GameInputLabel specialButton1Label;
    GameInputLabel specialButton2Label;
};
```


