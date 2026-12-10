---
author: sdgmiller
title: "D3D12_META_COMMAND_DESC"
description: "Describes a meta command."
kindex: D3D12_META_COMMAND_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_meta_command_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_META_COMMAND_DESC


Describes a meta command.



## Syntax

```cpp
typedef struct D3D12_META_COMMAND_DESC
{
    GUID Id;
    LPCWSTR Name;
    D3D12_GRAPHICS_STATES InitializationDirtyState;
    D3D12_GRAPHICS_STATES ExecutionDirtyState;
} D3D12_META_COMMAND_DESC
```

### Members
*Id*  
Type: GUID

A [GUID](https://learn.microsoft.com/windows/win32/api/guiddef/ns-guiddef-guid) uniquely identifying the meta command.


*Name*  
Type: LPCWSTR

The meta command name.


*InitializationDirtyState*  
Type: D3D12_GRAPHICS_STATES

Declares the command list states that are modified by the call to initialize the meta command. If all state bits are set, then that's equivalent to calling [ID3D12GraphicsCommandList::ClearState](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearstate_public.md).


*ExecutionDirtyState*  
Type: D3D12_GRAPHICS_STATES

Declares the command list states that are modified by the call to execute the meta command. If all state bits are set, then that's equivalent to calling [ID3D12GraphicsCommandList::ClearState](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_clearstate_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
