---
author: aablackm
title: "GetIsTitlePartition"
description: "Indicates whether the specified manifest is an ERA manifest."
kindex: GetIsTitlePartition
ms.topic: reference
edited: 03/29/2021
ms.date: '08/01/2022'
permissioned-type: public
---

# GetIsTitlePartition

Indicates whether the specified manifest is an ERA manifest.

<a id="syntaxSection"></a>

## Syntax

```cpp
HRESULT GetIsTitlePartition(
         PCWSTR manifestPath,
         BOOL* pIsTitlePartition
)
```

<a id="parametersSection"></a>

### Parameters

*manifestPath* &nbsp;&nbsp;\_In\_  
Type: PCWSTR

The path to the manifest.

*pIsTitlePartition* &nbsp;&nbsp;\_Out\_  
Type: BOOL\*

On return, indicates whether the specified manifest is an ERA manifest.

<a id="retvalSection"></a>

### Return value

Type: HRESULT

Returns `S_OK` if successful. Otherwise, returns an error code. For a list of error codes, see [Error Codes](../reference/errorcodes.md).

<a id="remarksSection"></a>

## Remarks

To determine whether the specified manifest is a Microsoft Game Development Kit (GDK) manifest, call [GetIsGameCorePartition](./getisgamecorepartition.md).

To determine the family name of a package for a specified application manifest, call [GetPackageFamilyNameFromManifest](./getpackagefamilynamefrommanifest.md).

For more information about packaging, see [Overview of packaging](../features\common\packaging\overviews/packaging.md).

<a id="requirementsSection"></a>

## Requirements

**Header:** packagingservices.h

**Library:** packagingservices.lib

**Supported platforms:** Windows (for Xbox console tools)

<a id="seealsoSection"></a>

## See also

[PackagingServices](../features\common\packaging\overviews/packaging.md)  



