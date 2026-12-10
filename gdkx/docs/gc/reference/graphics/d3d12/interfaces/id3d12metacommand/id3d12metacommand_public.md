---
author: sdgmiller
title: "ID3D12MetaCommand"
description: "Represents a meta command. A meta command is a Direct3D 12 object representing an algorithm that is accelerated by independent hardware vendors (IHVs). It's an opaque reference to a command generator that is implemented by the driver."
kindex: ID3D12MetaCommand
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: f44f0efc2871deb1c4c244f1bd5b5b782360f48b
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12metacommand.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12MetaCommand


Represents a meta command. A meta command is a Direct3D 12 object representing an algorithm that is accelerated by independent hardware vendors (IHVs). It's an opaque reference to a command generator that is implemented by the driver.

The lifetime of a meta command is tied to the lifetime of the command list that references it. So, you should only free a meta command if no command list referencing it is currently executing on the GPU.

A meta command can encapsulate a set of pipeline state objects (PSOs), bindings, intermediate resource states, and Draw/Dispatch calls. You can think of the signature of a meta command as being similar to a C-style function, with multiple in/out parameters, and no return value.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Pageable](../id3d12pageable/id3d12pageable_public.md)
