---
author: sdgmiller
title: "SetProcessDebugFlags (Xbox One family)"
description: "Sets the options to be used to debug a process."
kindex: SetProcessDebugFlags
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# SetProcessDebugFlags method (Xbox One family)  

Sets the options to use to debug a process.

## Syntax  

```cpp
public:
HRESULT SetProcessDebugFlags(
         D3D12XBOX_PROCESS_DEBUG_FLAGS Flags
)  
```

### Parameters  
  
*Flags*  
Type: D3D12XBOX_PROCESS_DEBUG_FLAGS

The options to use to debug a process, as a bitwise-OR combination of [D3D12XBOX_PROCESS_DEBUG_FLAGS](../../../enums/d3d12xbox_process_debug_flags.md) enumeration constants.  

### Return value

Type: HRESULT

One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).  

## Remarks

Use **SetProcessDebugFlags** to select an instrumented runtime that supports PIX profiling and runs with performance closer to that of retail.

To adjust the level of validation, call [SetDebugFlagsX](../../id3d12device/methods/id3d12device_setdebugflagsx.md).

The flags set by **SetProcessDebugFlags** are overwritten when you call [D3D12XboxCreateDevice](../../../functions/d3d12xboxcreatedevice.md) and set the *ProcessDebugFlags* member of the passed [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../../../structs/d3d12xbox_create_device_parameters.md) structure.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


