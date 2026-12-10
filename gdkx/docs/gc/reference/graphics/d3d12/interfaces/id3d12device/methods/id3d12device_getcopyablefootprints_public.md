---
author: sdgmiller
title: "GetCopyableFootprints"
description: "Gets a resource layout that can be copied. Helps the app fill-in D3D12_PLACED_SUBRESOURCE_FOOTPRINT and D3D12_SUBRESOURCE_FOOTPRINT when suballocating space in upload heaps."
kindex: ID3D12Device::GetCopyableFootprints
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getcopyablefootprints.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetCopyableFootprints


Gets a resource layout that can be copied.
Helps the app fill-in
[D3D12_PLACED_SUBRESOURCE_FOOTPRINT](../../../structs/d3d12_placed_subresource_footprint_public.md) and
[D3D12_SUBRESOURCE_FOOTPRINT](../../../structs/d3d12_subresource_footprint_public.md) when suballocating space in upload heaps.


## Syntax

```cpp
void GetCopyableFootprints(
    const D3D12_RESOURCE_DESC  pResourceDesc,
    UINT FirstSubresource,
    UINT NumSubresources,
    UINT64 BaseOffset,
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT  pLayouts,
    UINT  pNumRows,
    UINT64  pRowSizeInBytes,
    UINT64  pTotalBytes
)
```

### Parameters
*pResourceDesc [in]*  
Type: const D3D12_RESOURCE_DESC *

A description of the resource, as a pointer to a [D3D12_RESOURCE_DESC](../../../structs/d3d12_resource_desc_public.md) structure.


*FirstSubresource [in]*  
Type: UINT

Index of the first subresource in the resource.
The range of valid values is 0 to D3D12_REQ_SUBRESOURCES.


*NumSubresources [in]*  
Type: UINT

The number of subresources in the resource.  The range of valid values is 0 to (D3D12_REQ_SUBRESOURCES - <i>FirstSubresource</i>).


*BaseOffset*  
Type: UINT64

The offset, in bytes, to the resource.


*pLayouts [out, optional]*  
Type: D3D12_PLACED_SUBRESOURCE_FOOTPRINT *

A pointer to an array (of length <i>NumSubresources</i>) of
[D3D12_PLACED_SUBRESOURCE_FOOTPRINT](../../../structs/d3d12_placed_subresource_footprint_public.md) structures, to be filled with the description and placement of each subresource.


*pNumRows [out, optional]*  
Type: UINT *

A pointer to an array (of length <i>NumSubresources</i>) of integer  variables, to be filled with the number of rows for each subresource.


*pRowSizeInBytes [out, optional]*  
Type: UINT64 *

A pointer to an array (of length <i>NumSubresources</i>) of integer variables, each entry to be filled with the unpadded size in bytes of a row, of each subresource.


For example, if a Texture2D resource has a width of 32 and bytes per pixel of 4,

then <i>pRowSizeInBytes</i> returns 128.

<i>pRowSizeInBytes</i> should not be confused with <b>row pitch</b>, as examining <i>pLayouts</i> and getting the row pitch from that will give you 256 as it is aligned to D3D12_TEXTURE_DATA_PITCH_ALIGNMENT.


*pTotalBytes [out, optional]*  
Type: UINT64 *

A pointer to an integer variable, to be filled with the total size, in bytes.


### Return value
Type: void

None.

## Remarks

This routine assists the application in filling out
[D3D12_PLACED_SUBRESOURCE_FOOTPRINT](../../../structs/d3d12_placed_subresource_footprint_public.md) and
[D3D12_SUBRESOURCE_FOOTPRINT](../../../structs/d3d12_subresource_footprint_public.md) structures, when suballocating space in upload heaps.
The resulting structures are GPU adapter-agnostic, meaning that the values will not vary from one GPU adapter to the next.
<b>GetCopyableFootprints</b> uses specified details about resource formats, texture layouts, and alignment requirements (from the [D3D12_RESOURCE_DESC](../../../structs/d3d12_resource_desc_public.md) structure)  to fill out the subresource structures.
Applications have access to all these details, so this method, or a variation of it, could be  written as part of the app.



#### Examples

The [D3D12Multithreading](https://learn.microsoft.com/windows/desktop/direct3d12/working-samples) sample uses <b>ID3D12Device::GetCopyableFootprints</b> as follows:



```cpp
// Returns required size of a buffer to be used for data upload
inline UINT64 GetRequiredIntermediateSize(
_In_ ID3D12Resource* pDestinationResource,
_In_range_(0,D3D12_REQ_SUBRESOURCES) UINT FirstSubresource,
_In_range_(0,D3D12_REQ_SUBRESOURCES-FirstSubresource) UINT NumSubresources)
{
D3D12_RESOURCE_DESC Desc = pDestinationResource->GetDesc();
UINT64 RequiredSize = 0;

ID3D12Device* pDevice;
pDestinationResource->GetDevice(__uuidof(*pDevice), reinterpret_cast<void**>(&pDevice));
pDevice->GetCopyableFootprints(&Desc, FirstSubresource, NumSubresources, 0, nullptr, nullptr, nullptr, &RequiredSize);
pDevice->Release();

return RequiredSize;
}

```


Refer to the [Example Code in the D3D12 Reference](https://learn.microsoft.com/windows/desktop/direct3d12/notes-on-example-code).


<div class="code"></div>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RESOURCE_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-resource-desc)



[CD3DX12_SUBRESOURCE_FOOTPRINT](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-subresource-footprint)



[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)

