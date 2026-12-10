---
author: sdgmiller
title: "GetDisplayModeListX (Xbox Series consoles)"
description: "Gets the display modes that match the requested format and other input options."
kindex: IDXGIOutput::GetDisplayModeListX
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIOutput::GetDisplayModeListX (Xbox Series consoles)  

Gets the display modes that match the requested format and other input options.

This API is similar to [GetDisplayModeList](./idxgioutput_getdisplaymodelist.md), but provides more information specific to Xbox Series X&#124;S such as support for Variable Refresh Rate.

See [DXGIXBOX_MODE_DESC](../../../structs/dxgixbox_mode_desc.md) for more information.

This 

## Syntax  
  
```cpp
HRESULT GetDisplayModeListX(  
         DXGI_FORMAT EnumFormat,  
         UINT Flags,  
         UINT* pNumModes,  
         DXGIXBOX_MODE_DESC *pDesc  
)  
```  
  
### Parameters  
  
*EnumFormat* &nbsp;&nbsp;\_In\_  
Type: [DXGI_FORMAT](../../../enums/dxgi_format.md)  
  
The back buffer color format (see [DXGI_FORMAT](../../../enums/dxgi_format.md)).  This parameter is unused on Xbox Series X&#124;S.  Use the format of your back buffer.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
This parameter is unused on Xbox Series X&#124;S.  Use the value 0.
  
*pNumModes* &nbsp;&nbsp;\_Inout\_  
Type: UINT*  
  
Set pDesc to NULL so that pNumModes returns the number of display modes that match the format and the options. Otherwise, pNumModes returns the number of display modes returned in pDesc.  
  
**pDesc* &nbsp;&nbsp;\_Out\_writes\_to\_opt\_(*pNumModes,*pNumModes)  
Type: [DXGIXBOX_MODE_DESC](../../../structs/dxgixbox_mode_desc.md)  
  
A pointer to a list of display modes (see [DXGIXBOX_MODE_DESC](../../../structs/dxgixbox_mode_desc.md)); set to NULL to get the number of display modes.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK on success or E_INVALIDARG when called with invalid parameters.
  
## Remarks  
  
On Xbox Series X&#124;S, this API is designed for usage by titles wishing to check for display support of 120hz.  Titles should call this API and check for 120hz or 40hz support prior to calling [ID3D12Device::SetFrameIntervalX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device\methods/id3d12device_setframeintervalx.md) with D3D12XBOX_FRAME_INTERVAL_120_HZ or D3D12XBOX_FRAME_INTERVAL_40_HZ.

As shown, this API is designed to be called twice. First to get the number of modes available, and second to return a description of the modes.

```cpp
UINT num = 0;
DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;

pOutput->GetDisplayModeListX( format, 0, &num, 0 );

...

DXGIXBOX_MODE_DESC * pDescs = new DXGIXBOX_MODE_DESC[num];
pOutput->GetDisplayModeListX( format, 0, &num, pDescs );
```
  
## Requirements  
  
**Header:** d3d12_xs.h    
  
**Library:** d3d12_xs.lib    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[IDXGIOutput](./idxgioutput_takeownership.md)

  
  


