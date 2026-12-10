---
author: sdgmiller
title: "D3D12XBOX_DEBUG_FILTER_FLAGS (Xbox One family)"
description: "A set of flags that specify the actions to be taken in response to a specified validation error."
kindex: D3D12XBOX_DEBUG_FILTER_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DEBUG_FILTER_FLAGS (Xbox One family)  
  
A set of flags that specify the actions to be taken in response to a specified validation error.  

## Syntax
  
```cpp
typedef enum D3D12XBOX_DEBUG_FILTER_FLAGS  : UINT  
{  
    D3D12XBOX_DEBUG_FILTER_FLAG_NONE = 0x00000000,  
    D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_BREAKS = 0x00000001,  
    D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_OUTPUT = 0x00000002,  
    D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_CALLBACK = 0x00000004,  
    D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_FAILURE = 0x00000008,  
} D3D12XBOX_DEBUG_FILTER_FLAGS  
```  
  
## Constants
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DEBUG_FILTER_FLAG_NONE | When used in association with a non-zero error identifier, any actions registered for the identifier by a previous [SetDebugErrorFilterX](../interfaces/id3d12device/methods/id3d12device_setdebugerrorfilterx.md) will no longer be taken. When used in association with an error identifier of zero, all identifiers set for filtering will be unregistered and any allocated filter memory will be freed. |  
| D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_BREAKS | Disable debugger breakpoints for the associated identifier. |
| D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_OUTPUT | Disable debugger output for the associated identifier. |  
| D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_CALLBACK | Disable invocation of the registered debug callback for the associated identifier. |  
| D3D12XBOX_DEBUG_FILTER_FLAG_DISABLE_FAILURE | Attempt to disable a failure when the associated identifier is encountered. In some cases, this will inhibit invalidation of a command list and will produce the identified error. |  
  
## Remarks
  
`D3D12XBOX_DEBUG_FILTER_FLAGS` is a set of flags that specify the actions to be taken in response to a specified validation error. 
The [SetDebugErrorFilterX](../interfaces/id3d12device/methods/id3d12device_setdebugerrorfilterx.md) method uses this enumeration. 
To specify multiple actions, **OR** the values.
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also
  
[SetDebugErrorFilterX](../interfaces/id3d12device/methods/id3d12device_setdebugerrorfilterx.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md) 
  

