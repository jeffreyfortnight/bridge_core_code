---
author: sdgmiller
title: "CreateSharedHandle"
description: "Creates a shared handle to a heap, resource, or fence object."
kindex: ID3D12Device::CreateSharedHandle
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-createsharedhandle.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::CreateSharedHandle


Creates a shared handle to a heap, resource, or fence object.


## Syntax

```cpp
HRESULT CreateSharedHandle(
    ID3D12DeviceChild  pObject,
    const SECURITY_ATTRIBUTES  pAttributes,
    DWORD Access,
    LPCWSTR Name,
    HANDLE  pHandle
)
```

### Parameters
*pObject [in]*  
Type: ID3D12DeviceChild *

A pointer to the [ID3D12DeviceChild](../../id3d12devicechild/id3d12devicechild_public.md) interface that represents the heap, resource, or fence object to create for sharing.
The following interfaces (derived from <b>ID3D12DeviceChild</b>) are supported:


<ul>
<li>
[ID3D12Heap](../../id3d12heap/id3d12heap_public.md)
</li>
<li>
[ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)
</li>
<li>
[ID3D12Fence](../../id3d12fence/id3d12fence_public.md)
</li>
</ul>


*pAttributes [in, optional]*  
Type: const SECURITY_ATTRIBUTES *

A pointer to a **SECURITY_ATTRIBUTES** structure that contains two separate but related data members: an optional security descriptor, and a <b>Boolean</b> value that determines whether child processes can inherit the returned handle.


Set this parameter to <b>NULL</b> if you want child processes that the
application might create to not  inherit  the handle returned by
<b>CreateSharedHandle</b>, and if you want the resource that is associated with the returned handle to get a default security
descriptor.


The <b>lpSecurityDescriptor</b> member of the structure specifies a
[SECURITY_DESCRIPTOR](https://learn.microsoft.com/windows/desktop/api/winnt/ns-winnt-security_descriptor) for the resource.
Set this member to <b>NULL</b> if you want the runtime to assign a default security descriptor to the resource that is associated with the returned handle.
The ACLs in the default security descriptor for the resource come from the primary or impersonation token of the creator.
For more info, see [Synchronization Object Security and Access Rights](https://learn.microsoft.com/windows/desktop/Sync/synchronization-object-security-and-access-rights).


*Access*  
Type: DWORD

Currently the only value this parameter accepts is GENERIC_ALL.


*Name [in, optional]*  
Type: LPCWSTR

A <b>NULL</b>-terminated <b>UNICODE</b> string that contains the name to associate with the shared heap.
The name is limited to MAX_PATH characters.
Name comparison is case-sensitive.


If <i>Name</i> matches the name of an existing resource, <b>CreateSharedHandle</b> fails with [DXGI_ERROR_NAME_ALREADY_EXISTS](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-error).
This occurs because these objects share the same namespace.


The name can have a "Global\" or "Local\" prefix to explicitly create the object in the global or session namespace.
The remainder of the name can contain any character except the backslash character (\\).
For more information, see
[Kernel Object Namespaces](https://learn.microsoft.com/windows/desktop/TermServ/kernel-object-namespaces).
Fast user switching is implemented using Terminal Services sessions.
Kernel object names must follow the guidelines outlined for Terminal Services so that applications can support multiple users.


The object can be created in a private namespace.
For more information, see [Object Namespaces](https://learn.microsoft.com/windows/desktop/Sync/object-namespaces).


*pHandle [out]*  
Type: HANDLE *

A pointer to a variable that receives the NT HANDLE value to the resource to share.
You can use this handle in calls to access the resource.


### Return value
Type: HRESULT

Returns S_OK if successful; otherwise, returns one of the following values:


<ul>
<li>[DXGI_ERROR_INVALID_CALL](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-error) if one of the parameters is invalid.
</li>
<li>[DXGI_ERROR_NAME_ALREADY_EXISTS](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-error) if the supplied name of the resource to share is already associated with another resource.
</li>
<li>E_ACCESSDENIED if the object is being created in a protected namespace.</li>
<li>E_OUTOFMEMORY if sufficient memory is not available to create the handle.</li>
<li>Possibly other error codes that are described in the [Direct3D 12 Return Codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues) topic.
</li>
</ul>


## Remarks

Both heaps and committed resources can be shared. Sharing a committed resource shares the implicit heap along with the committed resource description, such that a compatible resource description can be mapped to the heap from another device.

For Direct3D 11 and Direct3D 12 interop scenarios, a shared fence is opened in DirectX 11 with the [ID3D11Device5::OpenSharedFence](https://learn.microsoft.com/windows/win32/api/d3d11_4/nf-d3d11_4-id3d11device5-opensharedfence) method, and a shared resource is opened with the [ID3D11Device::OpenSharedResource1](https://learn.microsoft.com/windows/win32/api/d3d11_1/nf-d3d11_1-id3d11device1-opensharedresource1) method.

For Direct3D 12, a shared handle is opened with the [ID3D12Device::OpenSharedHandle](./id3d12device_opensharedhandle_public.md) or the ID3D12Device::OpenSharedHandleByName method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


