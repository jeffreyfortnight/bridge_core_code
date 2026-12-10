---
author: sdgmiller
title: "ID3D12CommandSignature"
description: "A command signature object enables apps to specify indirect drawing, including the buffer format, command type and resource bindings to be used."
kindex: ID3D12CommandSignature
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12commandsignature.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandSignature


A command signature object enables apps to specify indirect drawing, including the buffer format, command type and resource bindings to be used.


## Remarks

To create a command signature, call [ID3D12Device::CreateCommandSignature](../id3d12device/methods/id3d12device_createcommandsignature_public.md), as described in [Indirect Drawing](https://learn.microsoft.com/windows/desktop/direct3d12/indirect-drawing).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Interfaces](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-interfaces)



[ExecuteIndirect](../id3d12graphicscommandlist/methods/id3d12graphicscommandlist_executeindirect_public.md)



[ID3D12Pageable](../id3d12pageable/id3d12pageable_public.md)
