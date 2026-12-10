---
author: sdgmiller
title: "SetBackgroundProcessingMode (Xbox Series consoles)"
description: "Not supported on Xbox."
kindex: ID3D12Device6::SetBackgroundProcessingMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device6::SetBackgroundProcessingMode (Xbox Series consoles)  

Not supported on Xbox.

## Syntax  
  
```cpp
HRESULT SetBackgroundProcessingMode(  
         D3D12_BACKGROUND_PROCESSING_MODE Mode,  
         D3D12_MEASUREMENTS_ACTION MeasurementsAction,  
         HANDLE hEventToSignalUponCompletion,  
         BOOL* pbFurtherMeasurementsDesired  
)  
```  
  
### Parameters  
  
*Mode* &nbsp;&nbsp;  
Type: D3D12_BACKGROUND_PROCESSING_MODE  
  
Not supported on Xbox.  
  
*MeasurementsAction* &nbsp;&nbsp;  
Type: [D3D12_MEASUREMENTS_ACTION](../../../enums/d3d12_measurements_action.md)  
  
Not supported on Xbox.  
  
*hEventToSignalUponCompletion* &nbsp;&nbsp;\_In\_opt\_  
Type: HANDLE  
  
Not supported on Xbox.  
  
*pbFurtherMeasurementsDesired* &nbsp;&nbsp;\_Out\_opt\_  
Type: BOOL*  
  
Not supported on Xbox.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  

[ID3D12Device6](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device6/id3d12device6.md)

