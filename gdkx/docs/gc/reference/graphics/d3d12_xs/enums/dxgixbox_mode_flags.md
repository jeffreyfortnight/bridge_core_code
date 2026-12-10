---
author: sdgmiller
title: "DXGIXBOX_MODE_FLAGS (Xbox Series consoles)"
description: "Flags indicating xbox specific display information."
kindex:
- DXGIXBOX_MODE_FLAGS
- VRR, Display Mode Flags
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIXBOX_MODE_FLAGS (Xbox Series consoles)  

Flags indicating Xbox Series X&#124;S specific display information.    

## Syntax  
  
```cpp
typedef enum DXGIXBOX_MODE_FLAGS    
{  
    DXGIXBOX_MODE_FLAG_NONE = 0x0,  
    DXGIXBOX_MODE_FLAG_VARIABLE_REFRESH_RATE = 0x1,  
} DXGIXBOX_MODE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| DXGIXBOX_MODE_FLAG_NONE | No additional display functionality.   |  
| DXGIXBOX_MODE_FLAG_VARIABLE_REFRESH_RATE | Variable Refresh Rate is supported.   |  
  
## Remarks  

Variable Refresh Rate (VRR) is enabled at a system level, therefore a title does not need to do anything to enable it. If for some reason a title wants to disable VRR, it can use the flag D3D12XBOX_PRESENT_FLAG_DISABLE_VARIABLE_REFRESH_RATE when calling the PresentX API. A title can determine if the attached display supports VRR by using DXGIXBOX_MODE_FLAG_VARIABLE_REFRESH_RATE with the returned flags from [IDXGIOutput::GetDisplayModeListX](../interfaces/IDXGIOutput/methods/idxgioutput_getdisplaymodelistx.md). Refer to the code snippet below. This could be useful in certain scenarios. For example, if VRR is supported, a title could adjust its dynamic resolution scaling to allow for running at higher resolutions more often.  


```cpp
bVRRSupported = false;

DXGIXBOX_MODE_DESC outputModes[32];
uint32_t outputModeCount = _countof(outputModes);

dxgiOutput->GetDisplayModeListX(backBufferFormat, 0, &outputModeCount, outputModes));

for (uint32_t i = 0; i < outputModeCount; ++i)
{
    m_vrrSupported |= (outputModes[i].Flags & DXGIXBOX_MODE_FLAG_VARIABLE_REFRESH_RATE) != 0;
}
```
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

