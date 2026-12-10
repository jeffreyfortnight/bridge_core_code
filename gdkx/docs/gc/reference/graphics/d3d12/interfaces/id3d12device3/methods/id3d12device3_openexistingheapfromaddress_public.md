---
author: sdgmiller
title: "OpenExistingHeapFromAddress"
description: "Creates a special-purpose diagnostic heap in system memory from an address. The created heap can persist even in the event of a GPU-fault or device-removed scenario."
kindex: ID3D12Device3::OpenExistingHeapFromAddress
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d65145b450dc6027c2511361395d1df791001755
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device3-openexistingheapfromaddress.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device3::OpenExistingHeapFromAddress


Creates a special-purpose diagnostic heap in system memory from an address. The created heap can persist even in the event of a GPU-fault or device-removed scenario.


## Syntax

```cpp
HRESULT OpenExistingHeapFromAddress(
    const void  pAddress,
    const IID & riid,
    void  ppvHeap
)
```

### Parameters
*pAddress [in]*  
Type: const void *

The address used to create the heap.


*riid*  
Type: const IID &

The globally unique identifier (<b>GUID</b>) for the heap interface ([ID3D12Heap](../../id3d12heap/id3d12heap_public.md)).

The <b>REFIID</b>, or <b>GUID</b>, of the interface to the heap can be obtained by using the <b>__uuidof()</b> macro. For example, <b>__uuidof(ID3D12Heap)</b> will retrieve the <b>GUID</b> of the interface to a heap.


*ppvHeap [out]*  
Type: void **

[SAL](https://learn.microsoft.com/visualstudio/code-quality/annotating-function-parameters-and-return-values?view=vs-2015&preserve-view=true): <code>_COM_Outptr_</code>

A pointer to a memory block. On success, the D3D12 runtime will write a pointer to the newly-opened heap into the memory block. The type of the pointer depends on the provided <b>riid</b> parameter.


### Return value
Type: HRESULT

This method returns <b>E_OUTOFMEMORY</b> if there is insufficient memory to open the existing heap. See [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) for other possible return values.


## Remarks

The heap is created in system memory and permits CPU access. It wraps the entire VirtualAlloc region.

Heaps can be used for placed and reserved resources, as orthogonally as other heaps. Restrictions may still exist based on the flags that cannot be app-chosen.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device3 interface](../gc\reference\graphics\d3d12_x\interfaces\id3d12device3/id3d12device3.md)

