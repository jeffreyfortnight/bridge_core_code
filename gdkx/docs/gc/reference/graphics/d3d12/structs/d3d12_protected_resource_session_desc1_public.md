---
author: sdgmiller
title: "D3D12_PROTECTED_RESOURCE_SESSION_DESC1"
description: "Describes flags and protection type for a protected resource session, per adapter."
kindex: D3D12_PROTECTED_RESOURCE_SESSION_DESC1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 586165cc8a117fdce141de4c8a3b4bb8be9d7cae
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_protected_resource_session_desc1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROTECTED_RESOURCE_SESSION_DESC1


Describes flags and protection type for a protected resource session, per adapter.



## Syntax

```cpp
typedef struct D3D12_PROTECTED_RESOURCE_SESSION_DESC1
{
    UINT NodeMask;
    D3D12_PROTECTED_RESOURCE_SESSION_FLAGS Flags;
    GUID ProtectionType;
} D3D12_PROTECTED_RESOURCE_SESSION_DESC1
```

### Members
*NodeMask*  
Type: UINT

The node mask. For single GPU operation, set this to zero. If there are multiple GPU nodes, then set a bit to identify the node (the device's physical adapter) to which the protected session applies. Each bit in the mask corresponds to a single node. Only 1 bit may be set.


*Flags*  
Type: D3D12_PROTECTED_RESOURCE_SESSION_FLAGS

Specifies the supported crypto sessions options.


*ProtectionType*  
Type: GUID

The GUID that represents the protection type. Microsoft defines **D3D12_PROTECTED_RESOURCES_SESSION_HARDWARE_PROTECTED**.

Using the **D3D12_PROTECTED_RESOURCES_SESSION_HARDWARE_PROTECTED** GUID is equivalent to calling [**ID3D12Device4::CreateProtectedResourceSession**](../interfaces/id3d12device4/methods/id3d12device4_createprotectedresourcesession_public.md).


## Remarks

## Requirements

**Header:** d3d12_x.h  
**Library:** d3d12_x.lib  
**Supported Platforms**: Xbox One family

## See Also
