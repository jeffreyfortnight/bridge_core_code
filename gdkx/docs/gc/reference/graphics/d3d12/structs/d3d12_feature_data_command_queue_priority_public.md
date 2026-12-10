---
author: sdgmiller
title: "D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY"
description: "Details the adapter's support for prioritization of different command queue types."
kindex: D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 67414882eaa5de6161aaffaacafbcf3ed4f52999
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_command_queue_priority.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY


Details the adapter's support for prioritization of different command queue types.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY
{
    D3D12_COMMAND_LIST_TYPE CommandListType;
    UINT Priority;
    BOOL PriorityForTypeIsSupported;
} D3D12_FEATURE_DATA_COMMAND_QUEUE_PRIORITY
```

### Members
*CommandListType*  
Type: D3D12_COMMAND_LIST_TYPE

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_In_</code>

The type of the command list you're interested in.


*Priority*  
Type: UINT

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_In_</code>

The priority level you're interested in.


*PriorityForTypeIsSupported*  
Type: BOOL

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-structs-and-classes): <code>_Out_</code>

On return, contains true if the specfied command list type supports the specified priority level; otherwise, false.


## Remarks

Use this structure with [CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) to determine the priority levels supported by various command queue types.

See the enumeration constant <b>D3D12_FEATURE_COMMAND_QUEUE_PRIORITY</b> in the [D3D12_FEATURE](../enums/d3d12_feature_public.md) enumeration.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
