---
author: M-Stahl
title: "Delete(std::string&, BlobNames&)"
description: "Deletes one or more blobs (files) from the specified container."
kindex: Wrappers.XGameSave.Provider.Delete(std::string&, BlobNames&)
ms.author: jgup
ms.topic: reference
ms.date: 02/23/2020
edited: 02/02/2021
applies-to: pc-gdk
permissioned-type: public
---

# Microsoft.Xbox.Wrappers.XGameSave.Provider.Delete(std::string&, BlobNames&)

Deletes one or more blobs (files) from the specified container.

<a id="syntaxSection"></a>

## Syntax

```cpp
HRESULT Delete(const std::string& containerName,
               const BlobNames& toDelete);
```

<a id="parametersSection"></a>

### Parameters

*containerName*&nbsp;&nbsp; \_In\_  
Type: std::string

The name of the container.

*toDelete*&nbsp;&nbsp;\_In\_  
Type: BlobNames

A vector that contains the names of the blobs to delete.

<a id="retvalSection"></a>

### Return value

Type: HRESULT

This method returns **S_OK** upon success, or an error code otherwise.

<a id="remarksSection"></a>

## Remarks

This method deletes the blobs named in the **BlobNames** vector.

You must call the [Initialize](../reference\system\Wrappers\classes\provider/xgamesave_wrapper_provider.md) method before you can call any other method from the `Provider` class.

To delete a single blob from a container, use [Delete(std::string&, std::string&)](../reference\system\Wrappers\classes\provider/xgamesave_wrapper_provider.md).

<a id="requirementsSection"></a>

## Requirements

**Header:** xgamesavewrappers.hpp

**Supported platforms:** Windows, Xbox One family consoles and Xbox Series consoles

<a id="seealsoSection"></a>

## See also

[Microsoft.Xbox.Wrappers.XGameSave.Provider](./xgamesave_wrapper_provider_getquota.md)  
[XGameSave wrapper members](../reference\system\Wrappers/xgamesave_wrapper_members.md)    


