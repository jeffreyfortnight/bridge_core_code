---
author: AlexYatskov
description: Retrieves the previous IGameInputReading based on a reference reading from an optionally filtered input stream.
edited: 03/06/2025
kindex: GetPreviousReading
ms.date: 10/21/2025
ms.topic: reference
permissioned-type: public
title: IGameInput::GetPreviousReading
---

# IGameInput::GetPreviousReading

Retrieves the previous [IGameInputReading](../../igameinputreading/igameinputreading.md) based on a reference reading from an optionally filtered input stream.

## Syntax

```cpp
HRESULT GetPreviousReading(
    IGameInputReading* referenceReading,
    GameInputKind inputKind,
    IGameInputDevice* device,
    IGameInputReading** reading
);
```

### Parameters

*referenceReading* &nbsp;&nbsp;\_In\_\
Type: IGameInputReading*

The returned `IGameInputReading` interface is read sequentially before this reference reading.

*inputKind* &nbsp;&nbsp;\_In\_\
Type: [GameInputKind](../../../enums/gameinputkind.md)

Filter for the types of input to pull the previous reading from. The `GameInputKind` interface is a flag variable. You may combine multiple values to filter on multiple constants. When multiple input kinds are specified, any readings that contain at least one of the input kinds will be matched and returned.

*device* &nbsp;&nbsp;\_In\_opt\_\
Type: IGameInputDevice*

Filter for the specific device to pull the previous reading from.

*reading* &nbsp;&nbsp;\_COM\_Outptr\_\
Type: IGameInputReading**

The returned `IGameInputReading` interface that comes sequentially before the `referenceReading` input.

### Return value

Type: HRESULT

Function result.

## Remarks

The [GetNextReading](./igameinput_getnextreading.md) and [GetPreviousReading](../reference\input\gameinput\interfaces\igameinput/igameinput.md) methods let apps walk through the input history reading by reading.

Returns a `NULL` value and failure `HRESULT` if there is no reading after the `referenceReading`, or if a device filter is provided for a disconnected device, or if too much time has elapsed and reference reading and returned reading have left the input-stream history buffer. The elapsed time error is rare for apps that continuously process input as the input stream maintains a half second of readings from each device in its history buffer.

The following code example demonstrates how to poll for all gamepad states from a specific device.

```cpp
Microsoft::WRL::ComPtr<IGameInput> gameInput;
Microsoft::WRL::ComPtr<IGameInputDevice> gamepad;
Microsoft::WRL::ComPtr<IGameInputReading> prevReading;

void PollGamepadInput() noexcept
{
    if (!prevReading)
    {
        if (SUCCEEDED(gameInput->GetCurrentReading(
            GameInputKindGamepad,
            nullptr,
            &prevReading)))
        {
            prevReading->GetDevice(&gamepad);

            // Application-specific code to process the initial reading
        }
    }

    else
    {
        Microsoft::WRL::ComPtr<IGameInputReading> nextReading;
        HRESULT hr = gameInput->GetNextReading(
            prevReading.Get(),
            GameInputKindGamepad,
            gamepad.Get(),
            &nextReading);

        if (SUCCEEDED(hr))
        {
            // Application-specific code to process the next reading

            prevReading = nextReading;
        }

        else if (hr != GAMEINPUT_E_READING_NOT_FOUND)
        {
            gamepad = nullptr;
            prevReading = nullptr;
        }
    }
}
```

## Requirements

[GameInput](../reference\input\gameinput/gameinput_members.md)  
[Overview of GameInput](../features\common\input\overviews/input-overview.md)   
[IGameInput_GetCurrentReading](./igameinput_getcurrentreading.md)    
[IGameInput_GetNextReading](./igameinput_getnextreading.md)  
[IGameInput](./igameinputdevice_getsupportedlightinggroups.md)

## Version History

| Version | Changes |
| --- | --- |
| **v0** | Introduced. |


