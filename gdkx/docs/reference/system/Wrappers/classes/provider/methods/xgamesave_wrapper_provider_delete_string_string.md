---
author: M-Stahl
title: "Delete(std::string&, std::string&)"
description: "Deletes the specified blobs (files) from the specified container."
kindex: Wrappers.XGameSave.Provider.Delete(std::string&, std::string&)
ms.author: jgup
ms.topic: reference
ms.date: 02/23/2020
edited: 02/02/2021
applies-to: pc-gdk
permissioned-type: public
---

# Microsoft.Xbox.Wrappers.XGameSave.Provider.Delete(std::string&, std::string&)

Deletes the specified blobs (files) from the specified container.

<a id="syntaxSection"></a>

## Syntax

```cpp
HRESULT Delete(const std::string& containerName,
               const std::string& blobName);
```

<a id="parametersSection"></a>

### Parameters

*containerName*&nbsp;&nbsp; \_In\_  
Type: std::string

The name of the container.

*blobName*&nbsp;&nbsp;\_In\_  
Type: std::string

The name of the blob to delete.

<a id="retvalSection"></a>

### Return value

Type: HRESULT

This method returns **S_OK** upon success, or an error code otherwise.

<a id="remarksSection"></a>

## Remarks

You must call the [Initialize](../reference\system\Wrappers\classes\provider/xgamesave_wrapper_provider.md) method before you can call any other method from the `Provider` class.

To delete one or more blobs from the specified container, call [Delete(std::string&, BlobNames&)](../reference\system\Wrappers\classes\provider/xgamesave_wrapper_provider.md).

To delete a container along with all of its blobs, call [Delete(std::string&)](../reference\system\Wrappers\classes\provider/xgamesave_wrapper_provider.md).

<a id="requirementsSection"></a>

## Requirements

**Header:** xgamesavewrappers.hpp
  
**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles

<a id="seealsoSection"></a>

## See also

[Microsoft.Xbox.Wrappers.XGameSave.Provider](./xgamesave_wrapper_provider_getquota.md)  
[XGameSave wrapper members](../reference\system\Wrappers/xgamesave_wrapper_members.md)


