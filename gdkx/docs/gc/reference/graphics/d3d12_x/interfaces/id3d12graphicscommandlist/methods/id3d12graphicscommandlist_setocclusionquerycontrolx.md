---
author: sdgmiller
title: "SetOcclusionQueryControlX (Xbox One family)"
description: "Configures the counters used in an occlusion query."
kindex:
- ID3D12GraphicsCommandList::SetOcclusionQueryControlX
- SetOcclusionQueryControlX
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetOcclusionQueryControlX (Xbox One family)  

Configures the counters used in an occlusion query.  

## Syntax  
  
```cpp
void SetOcclusionQueryControlX(  
         const D3D12XBOX_OCCLUSION_QUERY_CONTROL* pControl  
)  
```  
  
### Parameters  
  
*pControl* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_OCCLUSION_QUERY_CONTROL*](../../../structs/d3d12xbox_occlusion_query_control.md)  
  
A pointer to a **D3D12XBOX_OCCLUSION_QUERY_CONTROL** structure that contains a set of configuration parameters. To apply the default configuration, specify NULL.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)  
[SetPerfectOcclusionQueriesX](id3d12graphicscommandlist_setperfectocclusionqueriesx.md)

