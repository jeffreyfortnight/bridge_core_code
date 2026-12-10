---
author: AlexYatskov
description: Retrieves the contacts on a touch surface from an input reading.
edited: 10/21/2026
kindex: GetTouchSurfaceState
ms.author: alyatsko
ms.date: 10/21/2026
ms.topic: reference
permissioned-type: public
title: IGameInputReading::GetTouchSurfaceState
---

# IGameInputReading::GetTouchSurfaceState

Retrieves the contacts on a touch surface from an input reading.

## Syntax

```cpp
uint32_t GetTouchSurfaceState(
    uint32_t surfaceIndex,
    uint32_t contactArrayCount,
    GameInputTouchContact* contactArray
);
```

### Parameters

*surfaceIndex* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Index of the touch surface. Must be less than the value returned by [IGameInputDevice::GetTouchSurfaceCount](../../igameinputdevice/methods/igameinputdevice_gettouchsurfacecount.md).

*contactArrayCount* &nbsp;&nbsp;\_In\_\
Type: uint32_t

Number of elements in *contactArray*.

*contactArray* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(contactArrayCount, return)\
Type: [GameInputTouchContact](../../../structs/gameinputtouchcontact.md)*

Array that receives the contacts on the touch surface. Can be null.

### Return value

Type: uint32_t

If *contactArray* is null, returns the number of contacts on the touch surface. Otherwise, returns the number of contacts written to *contactArray*, which is the smaller of the number of contacts and *contactArrayCount*. Returns 0 if the reading doesn't contain touch data or if *surfaceIndex* isn't a valid surface index.

## Remarks

Each element of *contactArray* describes one contact, such as a finger, on the surface. Elements of *contactArray* that aren't written with a contact are set to zero. The `contactId` member of [GameInputTouchContact](../../../structs/gameinputtouchcontact.md) stays the same for as long as the contact remains on the surface, so you can use it to track a contact across readings.

To size *contactArray*, call [IGameInputReading::GetTouchContactCount](../reference\input\gameinput\interfaces\igameinput/igameinput.md), or use the `maxContactCount` member of [GameInputTouchSurfaceInfo](../../../structs/gameinputtouchsurfaceinfo.md) to allocate an array that's large enough for any reading. To interpret the contact coordinates, call [IGameInputDevice::GetTouchSurfaceInfo](../../igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md) with the same surface index.

Readings that contain touch data include `GameInputKindTouch` in [IGameInputReading::GetInputKind](./igameinputreading_getinputkind.md).

> [!NOTE]
> Touch support depends on the device and the platform.

The following example reads the contacts on every touch surface of a device.

```cpp
void ReadTouchContacts(
    _In_ IGameInputDevice* device,
    _In_ IGameInputReading* reading) noexcept
{
    const uint32_t surfaceCount = device->GetTouchSurfaceCount();
    for (uint32_t surfaceIndex = 0; surfaceIndex < surfaceCount; ++surfaceIndex)
    {
        GameInputTouchSurfaceInfo surfaceInfo = {};
        if (FAILED(device->GetTouchSurfaceInfo(surfaceIndex, &surfaceInfo)))
        {
            continue;
        }

        std::vector<GameInputTouchContact> contacts(surfaceInfo.maxContactCount);
        const uint32_t contactCount = reading->GetTouchSurfaceState(
            surfaceIndex,
            static_cast<uint32_t>(contacts.size()),
            contacts.data());

        for (uint32_t i = 0; i < contactCount; ++i)
        {
            const GameInputTouchContact& contact = contacts[i];

            // Normalize the position to the range [0, 1].
            const float x = static_cast<float>(contact.padX) / static_cast<float>(surfaceInfo.padWidth);
            const float y = static_cast<float>(contact.padY) / static_cast<float>(surfaceInfo.padHeight);

            // Application-specific code to handle contact.contactId at (x, y)
        }
    }
}
```

## Requirements

**Header:** GameInput.h

**Library:** gameinput.lib

**Supported platforms:** Windows, XBOX One family consoles and XBOX Series consoles

## See also

[Overview of GameInput](../features\common\input\overviews/input-overview.md)  
[IGameInputReading](./igameinputreading_getarcadestickstate.md)  
[IGameInputReading::GetTouchContactCount](../reference\input\gameinput\interfaces\igameinput/igameinput.md)  
[IGameInputDevice::GetTouchSurfaceInfo](../../igameinputdevice/methods/igameinputdevice_gettouchsurfaceinfo.md)  
[GameInputTouchContact](../../../structs/gameinputtouchcontact.md)  
[GameInputTouchSurfaceInfo](../../../structs/gameinputtouchsurfaceinfo.md)  

## Version History

| Version | Changes |
| --- | --- |
| **v4** | Introduced. |



