---
author: sdgmiller
title: "DeserializeStateObjectX (Xbox Series consoles)"
description: "Deserializes a raytracing pipeline state object (RTPSO) from a serialized RTPSO created by `SerializeStateObjectX`."
kindex: ID3D12Device8::DeserializeStateObjectX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device8::DeserializeStateObjectX (Xbox Series consoles)  

Deserializes a raytracing pipeline state object (RTPSO) from a serialized RTPSO created by [SerializeStateObjectX](./id3d12device8_serializestateobjectx.md).

## Syntax  
  
```cpp
HRESULT DeserializeStateObjectX(  
         const void* pSourceData,  
         UINT sourceDataSize,  
         ID3D12RootSignature* pRootSignature,  
         UINT Flags,  
         REFIID riid,  
         void** ppStateObjectFromSerialized  
)  
```  
  
### Parameters  
  
*pSourceData* &nbsp;&nbsp;\_In\_  
Type: void*  
  
The pointer to the source data for the serialized RTPSO.
  
*sourceDataSize* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The size of the serialized data, in bytes.
  
*pRootSignature* &nbsp;&nbsp;  
Type: ID3D12RootSignature*  
  
The root signature that matches the one with which the serialized RTPSO was made.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
This parameter is unused. Set this parameter to 0.
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
__uuifof(ID3D12StateObject)
  
*ppStateObjectFromSerialized* &nbsp;&nbsp;\_In\_  
Type: void**  
  
The pointer to the RTPSO in which to deserialize the serialized RTPSO.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  

## Remarks
In this early version of `DeserializeStateObjectX`, no user-memory management is implemented yet and the RTPSO is fully recreated inside the driver. The deserialized RTPSO can't participate in DXR collection linking because none of the source DXIL/RTPSO description is preserved during serialization.

## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)

  
  

