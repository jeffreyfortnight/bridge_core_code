---
author: sdgmiller
title: "D3D12XBOX_DEBUG_FLAGS (Xbox One family)"
description: "Specifies the flags used to perform debugging on Xbox One."
kindex: D3D12XBOX_DEBUG_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DEBUG_FLAGS (Xbox One family)  

Specifies the flags used to perform debugging on Xbox One.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DEBUG_FLAGS  : UINT  
{  
    D3D12XBOX_DEBUG_FLAG_NONE = 0x00000000,  
    D3D12XBOX_DEBUG_FLAG_API_ERROR_DISABLE_BREAKS = 0x00000001,  
    D3D12XBOX_DEBUG_FLAG_DISABLE_BARRIER_VALIDATION = 0x00000200,  
    D3D12XBOX_DEBUG_FLAG_ENABLE_TRANSITION_BARRIER_LOGGING = 0x00000400,  
    D3D12XBOX_DEBUG_FLAG_ENABLE_INVALID_ROOT_PARAMETER_VALIDATION = 0x00000800,  
    D3D12XBOX_DEBUG_FLAG_ENABLE_NULL_DESCRIPTOR_VALIDATION = 0x00001000,  
    D3D12XBOX_DEBUG_FLAG_ENABLE_NULL_VERTEX_BUFFER_VIEW_VALIDATION = 0x00002000,  
    D3D12XBOX_DEBUG_FLAG_ENABLE_OUT_OF_ORDER_CMD_LIST_VALIDATION = 0x00004000,  
    D3D12XBOX_DEBUG_FLAG_DISABLE_COMMON_STATE_PROMOTION_AND_DECAY = 0x00000000,  
} D3D12XBOX_DEBUG_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DEBUG_FLAG_NONE | No flags are set. |  
| D3D12XBOX_DEBUG_FLAG_API_ERROR_DISABLE_BREAKS | Disable debug breaks. By default, each validation error causes the driver to break into the debugger, and this shows the callstack of the error. This option disables these debug breaks. |  
| D3D12XBOX_DEBUG_FLAG_DISABLE_BARRIER_VALIDATION | Disable the validation of the resource transition barrier if that validation has a relatively high CPU cost due to the amount of validation work done at the **ExecuteCommandLists** time. |
| D3D12XBOX_DEBUG_FLAG_ENABLE_TRANSITION_BARRIER_LOGGING | Enables a debug-printed line of text when each resource transition barrier is processed by the validation code of the resource transition barrier. This log of information is useful in tracking down missing or incorrect resource transition barriers. |  
| D3D12XBOX_DEBUG_FLAG_ENABLE_INVALID_ROOT_PARAMETER_VALIDATION | Enables additional checking during validation of the resource transition barrier. Raises an error when a root parameter is used by a draw or dispatch without having been set to a valid value after the previous change in the root signature. Because this condition is often benign, this validation is disabled by default. |  
| D3D12XBOX_DEBUG_FLAG_ENABLE_NULL_DESCRIPTOR_VALIDATION | Enables additional checking during validation of the resource transition barrier. Raises an error when a null descriptor is being referenced by a draw or dispatch. This condition might be benign or an expected behavior, but if not expected, it might also be a correctness bug. |  
| D3D12XBOX_DEBUG_FLAG_ENABLE_NULL_VERTEX_BUFFER_VIEW_VALIDATION | Enables additional checking during validation of the resource transition barrier. Raises an error when a null vertex buffer view is being referenced by a draw. This condition might be benign or an expected behavior, but if not expected, it might also be a correctness bug. |  
| D3D12XBOX_DEBUG_FLAG_ENABLE_OUT_OF_ORDER_CMD_LIST_VALIDATION | Enables out-of-order command list validation. |  
| D3D12XBOX_DEBUG_FLAG_DISABLE_COMMON_STATE_PROMOTION_AND_DECAY | Deprecated. |  
  
## Remarks  
  
This enumeration is passed into [SetDebugFlagsX](../interfaces/id3d12device/methods/id3d12device_setdebugflagsx.md) and returned by [GetDebugFlagsX](../interfaces/id3d12device/methods/id3d12device_getdebugflagsx.md).  
  
Enumeration value **D3D12XBOX_DEBUG_FLAG_DISABLE_COMMON_STATE_PROMOTION_AND_DECAY** is deprecated and is defined as 0x00000000, to nullify any effect it might have on existing code that uses it. This value will be removed in a future release.  
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

