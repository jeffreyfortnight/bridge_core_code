---
author: sdgmiller
title: "DispatchMeshX (Xbox Series consoles)"
description: "An extension method to allow for a finer control of the Mesh Shader launches."
kindex: ID3D12GraphicsCommandList::DispatchMeshX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::DispatchMeshX (Xbox Series consoles)  

An extension method to allow for a finer control of the Mesh Shader launches. It is possible to launch either the Amplification Shader or the Mesh Shader of the currently bound PSO.

## Syntax  
  
```cpp
void DispatchMeshX(  
         UINT ThreadGroupCountX,  
         UINT64 Flags,  
         UINT64 IndirectArgsPointer,  
         UINT64 PayloadPointer  
)  
```  
  
### Parameters  
  
*ThreadGroupCountX* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
All Mesh Shader invocations on Xbox are one-dimensional. This parameter specifies how many threadgroups to launch.
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Value 0 -- launch Mesh Shader threadgroups
Value 1 -- launch Amplification Shader threadgroups
  
*IndirectArgsPointer* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Pointer to the destination indirect arguments for the Amplification Shader to write to.  
The records written are of the form D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH_X.  
If this is to be used in an execute indirect call then the pointer needs to be pointing inside a buffer resource with D3D12XBOX_RESOURCE_FLAG_ALLOW_INDIRECT_BUFFER flag.  
This pointer needs to be 256B aligned and can't have more than 40b set in it (the ABI shifts it right 8b into a 32b value before passing it to the shader).  
The pointer has to be 0 when Amplification Shader is not selected.  
The buffer should be sufficiently sized to fit ThreadGroupCountX instances of D3D12XBOX_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH_X.
  
*PayloadPointer* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Pointer to the destination or the source of the Mesh Shader payload storage.  
If the Amplification Shader is selected then it points to where the per-threadgroup payload is written. The payload pointer must be 256B aligned when used as destination (the ABI shifts it right 8b into a 32b value before passing into the shader).  
If the Mesh Shader is selected then it points to the source of the payload used in the Mesh Shader. The payload pointer must be 16B aligned when used as source.  
In either case the buffer can't have more than 40 bits set.
  
  
### Return value  
Type: void
    
## Remarks  

When a regular DispatchMesh is called, the driver uses this functionality essentially but provides the execute indirect command signature and temporary buffers.

Here are some usage examples

1. Launching a Mesh Shader only with a manually passed payload pointer
    ```cpp
            pCmdList->DispatchMeshX(NUM_THREADGROUPS,
                0,
                0,
                (UINT64)m_payloaData);
    ```
  
2. Launching an Amplification Shader and then Execute Indirect the Mesh Shader
    ```cpp
            // Run the amp shader
                pCmdList->DispatchMeshX(numTGs,
                    flags,
                    pointerToIndirectArg,
                    pointerToPayload);

                // Barrier
                auto uavBarrier = CD3DX12_RESOURCE_BARRIER::UAV(nullptr);
                pCmdList->ResourceBarrier(1, &uavBarrier);

                // Run the MS
                pCmdList->ExecuteIndirect(
                    m_pCommandSignature,
                    NUM_INDIRECT_COMMANDS_COUNT,    // MaxCommandCount
                    m_indirectArgsStorage,          // pArgumentBuffer
                    0,                              // ArgumentBufferOffset
                    nullptr,                        // pCountBuffer
                    0);
    ```


## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

  
  


