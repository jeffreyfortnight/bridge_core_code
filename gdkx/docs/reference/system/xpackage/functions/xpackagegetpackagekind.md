---
author: elroyc
title: "XPackageGetPackageKind"
description: "Returns the type of installation package identified by a package identifier."
kindex: XPackageGetPackageKind
ms.author: elroyc
ms.topic: reference
edited: 07/22/2026
applies-to: pc-gdk
ms.date: '07/22/2026'
permissioned-type: public
---

# XPackageGetPackageKind  

Returns the type of installation package identified by a package identifier.  

## Syntax  
  
```cpp
HRESULT XPackageGetPackageKind(  
         _In_z_ const char* packageIdentifier,  
         _Out_ XPackageKind* kind  
)
```  
  
### Parameters  
  
*packageIdentifier* &nbsp;&nbsp;\_In\_z\_  
Type: char*  

  
A string that uniquely identifies the installed package on the disk. For more information about package identifiers, see [Manage and license downloadable content (DLC)](../store\commerce\fundamentals/xstore-manage-and-license-optional-packages.md).


*kind* &nbsp;&nbsp;\_Out\_  
Type: [XPackageKind](../enums/xpackagekind.md)*  

  
On return, contains the [XPackageKind](../enums/xpackagekind.md) value that describes the package.  


  
### Return value
Type: HRESULT
  
`S_OK` on success, or an error code otherwise.  
  
## Remarks  
  
Use `XPackageGetPackageKind` when you have a package identifier and need to determine whether it refers to a game, a downloadable content (DLC) package, or a Publisher Content package. When you already know the kind you want to work with, prefer passing the corresponding [XPackageKind](../enums/xpackagekind.md) value to [XPackageEnumeratePackages](./xpackageenumeratepackages.md) so that enumeration returns only matching packages.

Refer to the following code example.

```cpp
XPackageKind kind;
HRESULT hr = XPackageGetPackageKind(packageIdentifier, &kind);
if (SUCCEEDED(hr) && kind == XPackageKind::PublisherContent)
{
    // Handle Publisher Content.
}
```

## Requirements

**Header:** XPackage.h

**Supported platforms:** Windows, XBOX One family consoles, and XBOX Series consoles

## See also

[XPackage](../reference\system\xpackage/xpackage_members.md)  
[XPackageKind](../enums/xpackagekind.md)  
[XPackageEnumeratePackages](./xpackageenumeratepackages.md)  
[Publisher Content packages](../features\common\packaging/packaging-publisher-content.md)  



