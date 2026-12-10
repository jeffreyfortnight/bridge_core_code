---
author: sdgmiller
title: "GetPageFaultAllocationOutput"
description: "Retrieves the Device Removed Extended Data (DRED) page fault data."
kindex: ID3D12DeviceRemovedExtendedData::GetPageFaultAllocationOutput
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: dd61202b7080ba5bb83f87d5d3d4f3d20a25bc5f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12deviceremovedextendeddata-getpagefaultallocationoutput.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12DeviceRemovedExtendedData::GetPageFaultAllocationOutput


Retrieves the Device Removed Extended Data (DRED) page fault data, including matching allocation for both living and recently-deleted runtime objects. The object whose address is passed receives the data.


## Syntax

```cpp
HRESULT GetPageFaultAllocationOutput(
    D3D12_DRED_PAGE_FAULT_OUTPUT  pOutput
)
```

### Parameters
*pOutput*  
Type: D3D12_DRED_PAGE_FAULT_OUTPUT *

An output parameter that takes the address of a [D3D12_DRED_PAGE_FAULT_OUTPUT](../../../structs/d3d12_dred_page_fault_output_public.md) object.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [HRESULT](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/desktop/com/com-error-codes-10). Returns **DXGI_ERROR_NOT_CURRENTLY_AVAILABLE** if the device is *not* in a removed state. Returns **DXGI_ERROR_UNSUPPORTED** if page fault reporting has not been enabled with [ID3D12DeviceRemovedExtendedDataSettings::SetPageFaultEnablement](../../id3d12deviceremovedextendeddatasettings/methods/id3d12deviceremovedextendeddatasettings_setpagefaultenablement_public.md).


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [ID3D12DeviceRemovedExtendedData interface](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
* [Use DRED to diagnose GPU faults](https://learn.microsoft.com/windows/desktop/direct3d12/use-dred)


