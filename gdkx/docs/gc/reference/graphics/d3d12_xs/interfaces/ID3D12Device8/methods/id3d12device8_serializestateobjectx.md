---
author: sdgmiller
title: "SerializeStateObjectX (Xbox Series consoles)"
description: "Creates a serialize RTPSO that can be saved to disk and reloaded with DeserializeStateObjectX."
kindex: ID3D12Device8::SerializeStateObjectX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::SerializeStateObjectX (Xbox Series consoles)  

Use this function to create a serialize RTPSO that can be saved to disk and reloaded with DeserializeStateObjectX.

## Syntax  
  
```cpp
HRESULT SerializeStateObjectX(  
         ID3D12StateObject* pStateObjectToSerialize,  
         UINT Flags,  
         IXDXRBlob** ppOutput  
)  
```  
  
### Parameters  
  
*pStateObjectToSerialize* &nbsp;&nbsp;\_In\_  
Type: ID3D12StateObject*  
  
RTPSO to serialize
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Set to 0 at the moment
  
*ppOutput* &nbsp;&nbsp;\_Out\_  
Type: IXDXRBlob**  
  
A blob with contents of serialized RTPSO.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
  
## Remarks  
None of the source DXIL or RTPSO Desc is saved, therefore the local root signatures and associations aren't saved and can't be verified during DeserializeStateObjectX step. They are still supported though because the root signatures are processed in the compiler to generate machine code that is baked into the underlying compute shaders. At the moment the compute shader containing the XDXR functions is saved, along with the bare minimum (like function names) to re-generate DXR Shader Identifiers.


## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

