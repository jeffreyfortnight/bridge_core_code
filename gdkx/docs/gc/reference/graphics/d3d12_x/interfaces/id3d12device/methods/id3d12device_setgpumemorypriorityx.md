---
author: sdgmiller
title: "SetGpuMemoryPriorityX (Xbox One family)"
description: "Sets the priority of non-coherent GPU memory traffic against other traffic, such as CPU, audio, and IO device traffic."
kindex:
- ID3D12Device::SetGpuMemoryPriorityX
- SetGpuMemoryPriorityX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetGpuMemoryPriorityX (Xbox One family)  
  
Sets the priority of non-coherent GPU memory traffic against other traffic, such as CPU, audio, and IO device traffic.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT SetGpuMemoryPriorityX(  
         UINT Priority  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*Priority* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The priority of non-coherent GPU memory traffic against other traffic, such as CPU, audio, and IO device traffic. The default priority is 5. The highest priority is 10. Priorities 0 through 4 are not supported at this time.  
  
<a id="retvalSection"></a>
  
### Return value

Type: HRESULT  
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method sets the priority of non-coherent GPU memory traffic against other traffic, such as CPU, audio, and IO device traffic. Setting the GPU memory priority higher than default might help titles bound by memory-intensive GPU workloads.  
  
The GPU memory priority doesn't affect GPU ESRAM transactions, because the GPU already has exclusive access to ESRAM. The GPU memory priority returns to default whenever the title is suspended or constrained, or whenever an SRA application is snapped. The GPU memory priority will automatically return to the chosen value when the title is resumed or when the SRA application is unsnapped.  
  
For more information about the Xbox One GPU memory system, see Xbox One GPU Memory Access: ONION, GARLIC, and more [(Xbox Developer Downloads->Xbox One->All Xbox One XDK CHMs)](https://www.microsoft.com/en-us/software-download/devcenter).  <!-- Note that the "en-us" is required for this link, it will not resolve without it in the URL --->
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Library:**  d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


