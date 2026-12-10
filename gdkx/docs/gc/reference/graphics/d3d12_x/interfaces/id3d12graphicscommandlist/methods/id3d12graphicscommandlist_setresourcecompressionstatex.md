---
author: sdgmiller
title: "SetResourceCompressionStateX (Xbox One family)"
description: "Sets the compression state of a resource."
kindex:
- ID3D12GraphicsCommandList::SetResourceCompressionStateX
- SetResourceCompressionStateX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::SetResourceCompressionStateX (Xbox One family)  

Sets the compression state of a resource.  

## Syntax  
  
```cpp
void SetResourceCompressionStateX(  
         ID3D12Resource* pResource,  
         D3D12XBOX_COMPRESSION_STATE_FLAGS CompressionStateFlags,  
         D3D12_RESOURCE_STATES PreserveFlags  
)  
```  
  
### Parameters  
  
*pResource* &nbsp;&nbsp;\_Inout\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  
  
The resource as a pointer to an **ID3D12Resource** object.  

*CompressionStateFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_COMPRESSION_STATE_FLAGS](../../../enums/d3d12xbox_compression_state_flags.md)  
  
Flags that specify the compression state.  

*PreserveFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12_RESOURCE_STATES](../../../enums/d3d12_resource_states.md)  
  
Flags that specify the resource states to preserve.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

