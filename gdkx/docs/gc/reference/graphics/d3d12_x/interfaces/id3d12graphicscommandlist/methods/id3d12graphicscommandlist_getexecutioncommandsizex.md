---
author: sdgmiller
title: "GetExecutionCommandSizeX (Xbox One family)"
description: "Queries a bundle command list for its required allocation size."
kindex:
- ID3D12GraphicsCommandList::GetExecutionCommandSizeX
- GetExecutionCommandSizeX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::GetExecutionCommandSizeX (Xbox One family)  

Queries a bundle command list for its required allocation size.  

## Syntax  
  
```cpp
UINT GetExecutionCommandSizeX(  
)  
```  
  
### Parameters

None.  
  
### Return value

Type: UINT
  
The method returns the bundle command list allocation size that is required to store all bundle commands if a **Close** is performed immediately after the **GetExecutionCommandSizeX** query.
  
## Remarks  

The return value of this method is useful in the creation of bundles that can be maintained and executed independently of the command list object used in their construction.  
  
For typical usage of this method, see [CloseBundleX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)


