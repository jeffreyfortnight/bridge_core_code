---
author: sdgmiller
title: "GetSessionStatus"
description: "Gets the status of the protected session."
kindex: ID3D12ProtectedSession::GetSessionStatus
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1b5d0bcdd134b975a1f3733162ce79e3c37e1754
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12protectedsession-getsessionstatus.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12ProtectedSession::GetSessionStatus


Gets the status of the protected session.




## Syntax

```cpp
D3D12_PROTECTED_SESSION_STATUS GetSessionStatus(
)
```

### Parameters
### Return value
Type: D3D12_PROTECTED_SESSION_STATUS

The status of the protected session. If the returned value is [D3D12_PROTECTED_SESSION_STATUS_INVALID](../../../enums/d3d12_protected_session_status_public.md), then you need to wait for a uniqueness value bump to reuse the resource if the session is an [ID3D12ProtectedResourceSession](../../id3d12protectedresourcesession/id3d12protectedresourcesession_public.md).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12ProtectedSession](../gc\reference\graphics\d3d12\interfaces\id3d12protectedsession/id3d12protectedsession_public.md)

