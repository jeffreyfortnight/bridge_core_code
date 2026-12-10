---
author: sdgmiller
title: "SetDeleteOnDestroy"
description: "When all cache session objects corresponding to a given cache are destroyed, the cache is cleared."
kindex: ID3D12ShaderCacheSession::SetDeleteOnDestroy
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12shadercachesession-setdeleteondestroy.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12ShaderCacheSession::SetDeleteOnDestroy


When all cache session objects corresponding to a given cache are destroyed, the cache is cleared.

See **Remarks** for the ways in which a disk cache can be cleared.


## Remarks

A disk cache can be cleared in one of the following ways.

* Explicitly, by calling **SetDeleteOnDestroy** on the session object, and then releasing the session.
* Explicitly, in developer mode, by calling [ID3D12Device9::ShaderCacheControl](../../id3d12device9/methods/id3d12device9_shadercachecontrol_public.md) with [D3D12_SHADER_CACHE_KIND_FLAG_APPLICATION_MANAGED](../../../enums/d3d12_shader_cache_kind_flags_public.md).
* Implicitly, by creating a session object with a version that doesn't match the version used to create it.
* Externally, by the disk cleanup utility enumerating it and clearing it. This won't happen for caches created with the [D3D12_SHADER_CACHE_FLAG_USE_WORKING_DIR](../../../enums/d3d12_shader_cache_flags_public.md) flag.
* Manually, by deleting the files (`*.idx`, `*.val`, and `*.lock`) stored on disk for [D3D12_SHADER_CACHE_FLAG_USE_WORKING_DIR](../../../enums/d3d12_shader_cache_flags_public.md) caches. Your application shouldn't attempt to do this for caches stored outside of the working directory.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)
