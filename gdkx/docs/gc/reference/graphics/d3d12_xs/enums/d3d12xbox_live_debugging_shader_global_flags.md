---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS (Xbox Series consoles)"
description: "Flags used to specify which shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS (Xbox Series consoles)  

Flags used to specify when to debug live. Current list of flags allows enabling live debugging when a shader throws numeric or memory exceptions.

## Syntax  

```cpp
enum D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS
{
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_NAN = 0x02,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_FLOAT_DIVIDE_BY_ZERO = 0x04,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_INTEGER_DIVIDE_BY_ZERO = 0x08,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_OVERFLOW = 0x10,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_UNDERFLOW = 0x20,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_MEMORY_EXCEPTION = 0x40,
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_ALL_EXCEPTIONS =
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_NAN |
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_FLOAT_DIVIDE_BY_ZERO |
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_INTEGER_DIVIDE_BY_ZERO |
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_OVERFLOW |
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_UNDERFLOW |
    D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_MEMORY_EXCEPTION,
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_NAN | Live debug a shader that throws a NAN exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_FLOAT_DIVIDE_BY_ZERO | Live debug a shader that throws a float-divide-by-zero exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_INTEGER_DIVIDE_BY_ZERO | Live debug a shader that throws an integer-divide-by-zero exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_OVERFLOW | Live debug a shader that throws an overflow exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_UNDERFLOW | Live debug a shader that throws an underflow exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_MEMORY_EXCEPTION | Live debug a shader that throws a memory exception. |
| D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS_ALL_EXCEPTIONS | Live debug a shader that throws any of the above exceptions. |
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

[EnableLiveDebuggingX](../interfaces/ID3D12Device11/methods/id3d12device11_enablelivedebuggingx.md)

