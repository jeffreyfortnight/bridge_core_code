---
author: mattlee
title: "XGSuggestSwizzleMode (Xbox Series consoles)"
description: "Computes the correct swizzle mode for the specified resource description."
kindex: XGSuggestSwizzleMode
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGSuggestSwizzleMode (Xbox Series consoles)  

Computes the correct swizzle mode for the specified resource description, using flags to specify the desired performance/memory footprint trade off.

## Syntax  
  
```cpp
HRESULT XGSuggestSwizzleMode(
    const XG_RESOURCE_DESC* pResourceDesc,
    XG_SUGGEST_SWIZZLE_MODE_FLAGS Flags,
    XG_TEXTURE_LAYOUT* pTextureLayout
)
```  
  
### Parameters  
  
*pResourceDesc* &nbsp;&nbsp;\_In\_  
Type: const [XG_RESOURCE_DESC](../../xg__NR/structs/xg_resource_desc.md)*
  
The resource description structure as an [XG_RESOURCE_DESC](../../xg__NR/structs/xg_resource_desc.md) struct.

The Layout field in the pResourceDesc parameter is ignored if it contains one of the extension XG_TEXTURE_LAYOUT_SWIZZLE_MODE_* values. Use a Layout value of XG_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE to indicate a reserved/tiled resource.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [XG_SUGGEST_SWIZZLE_MODE_FLAGS](../enums/xg_suggest_swizzle_mode_flags.md)
  
Flags affecting swizzle mode selection.

Either XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_PERFORMANCE or XG_SUGGEST_SWIZZLE_MODE_FLAG_OPTIMIZE_FOR_MEMORY_FOOTPRINT can be specified to select a swizzle mode optimized for maximum GPU performance or smallest graphics memory footprint, respectively. 
If neither optimize for performance or optimize for memory footprint are specified, the driver's suggestion will optimize for performance.
  
*pTextureLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_TEXTURE_LAYOUT](../../xg__NR/enums/xg_texture_layout.md)*
  
The suggested swizzle mode chosen by the driver, in XG_TEXTURE_LAYOUT form.
This will always be one of the Xbox extension values (XG_TEXTURE_LAYOUT_SWIZZLE_MODE_*) that directly specifies a hardware swizzle mode.
  
### Return value

Type: HRESULT
  
Returns S_OK if successful; otherwise, returns E_INVALIDARG if any of the inputs are missing or not correct.
 
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

