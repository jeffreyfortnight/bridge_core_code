---
author: sdgmiller
title: "ID3D12Pageable"
description: "An interface from which many other core interfaces inherit from. It indicates that the object type encapsulates some amount of GPU-accessible memory; but does not strongly indicate whether the application can manipulate the object's residency."
kindex: ID3D12Pageable
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nn-d3d12-id3d12pageable.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Pageable


An interface from which many other core interfaces inherit from. It indicates that the object type encapsulates some amount of GPU-accessible memory; but does not strongly indicate whether the application can manipulate the object's residency.


## Remarks

For more details, refer to [Memory Management in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/memory-management) and the [MakeResident](../id3d12device/methods/id3d12device_makeresident_public.md) method reference.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Interfaces](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-interfaces)



[Creating Descriptor Heaps](https://learn.microsoft.com/windows/desktop/direct3d12/creating-descriptor-heaps)



[ID3D12DeviceChild](../id3d12devicechild/id3d12devicechild_public.md)
