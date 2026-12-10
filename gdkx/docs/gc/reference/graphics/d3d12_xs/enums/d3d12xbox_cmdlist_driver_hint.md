---
author: sdgmiller
title: "D3D12XBOX_CMDLIST_DRIVER_HINT (Xbox Series consoles)"
description: "Hints passed to a Command List in order to alter internal driver behaviour"
kindex: D3D12XBOX_CMDLIST_DRIVER_HINT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_CMDLIST_DRIVER_HINT (Xbox Series consoles)  

Hints passed to a Command List in order to alter internal driver behaviour. To be used with the [DriverHintX](../interfaces/ID3D12GraphicsCommandList/methods/id3d12graphicscommandlist_driverhintx.md) Command List API.

## Syntax  
  
```cpp
enum D3D12XBOX_CMDLIST_DRIVER_HINT    
{  
    D3D12XBOX_CMDLIST_DRIVER_HINT_BEGIN_ALTERNATIVE_COMPUTE_PSO_RENDERING,  
    D3D12XBOX_CMDLIST_DRIVER_HINT_END_ALTERNATIVE_COMPUTE_PSO_RENDERING,
    D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR,
    D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_COPY,
    D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_CMDLIST_DRIVER_HINT_BEGIN_ALTERNATIVE_COMPUTE_PSO_RENDERING | Internal only  |  
| D3D12XBOX_CMDLIST_DRIVER_HINT_END_ALTERNATIVE_COMPUTE_PSO_RENDERING | Internal only   | 
| D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR | If applied the driver will not insert any pipeline synchronisation or cache flushes during clear opterations   |  
| D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_COPY | If applied the driver will not insert any pipeline synchronisation or cache flushes during copy opterations   |  
| D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY | The combination of the two above hints   |  

  
## Remarks  

```cpp  
D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR
D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_COPY
D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY
```

D3D12 API calls to clear or copy resources internally require synchronisation to ensure correctness due to Read After Write hazards (RAW). For example, the driver may choose to perform a Render Target clear using a Dispatch operation for efficiency purposes in which case any outstanding Pixel Shader work must be flushed as it is unknown to the driver if there are draws in flight which are writing to the Render Target in question, the end result is that all clear/copy work will be serialized on the GPU. The performance impact of the driver needing to be conservative can large, particularly when the application wants to clear/copy many resources in a row. 

In many cases the sychronisation can be safely omitted because it is known to the application developer that the RAW hazard isn't present in their particular scenario. In this case the application can use the above hints to put the Command List into a mode in which the synchronisation will not be inserted into the command stream by the driver. Calling the hint API with one of these flags as in the feature field and a non-zero value for the value field will put the Command List into 'no sync mode' and conversely a value of 0 will return the command list to normal operation. Command Lists will also return to normal operation during calls to Reset.

The driver will insert synchronisation that it would usually insert during the Clear/Copy call during the call to [DriverHintX](../interfaces/ID3D12GraphicsCommandList/methods/id3d12graphicscommandlist_driverhintx.md) to allow the cost to be amortized for long sequences of clears/copies.

The expected usage is as follows:

```cpp
    pList->DriverHintX(D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY, 1); // Driver will synchronize here
        pList->ClearRenderTargetView(...);
        pList->ClearRenderTargetView(...);
        pList->ClearDepthStencilView(...);
        pList->CopyResource(...);
        etc
    pList->DriverHintX(D3D12XBOX_CMDLIST_DRIVER_HINT_DONT_SYNC_ON_CLEAR_OR_COPY, 0); // Driver also synchronize here, safe to use clear/copied resources without hazard
```  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

