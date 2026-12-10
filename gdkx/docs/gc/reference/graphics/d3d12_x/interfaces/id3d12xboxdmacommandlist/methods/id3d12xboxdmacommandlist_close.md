---
author: sdgmiller
title: "ID3D12XboxDmaCommandList::Close (Xbox One family)"
description: "Gracefully cleans up the running streams."
kindex:
- ID3D12XboxDmaCommandList::Close
- Close
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::Close (Xbox One family)  

Closes and cleans up the running streams.  

## Syntax  
  
```cpp
HRESULT Close(  
)  
```  
  
### Parameters  
  
None.

### Return value

Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)

