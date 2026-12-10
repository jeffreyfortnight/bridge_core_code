---
author: sdgmiller
title: "XBTCRefCountedResource (Interface contents)"
description: "Reserved for internal use."
kindex: XBTCRefCountedResource
ms.author: jstanard
ms.topic: reference-internal
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCRefCountedResource
  
Reserved for internal use.
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp  
class XBTCRefCountedResource  
```  
  
<a id="publicmethodsSection"></a>
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [~XBTCRefCountedResource](./methods/xbtcrefcountedresource_~xbtcrefcountedresource.md) | Reserved for internal use. |  
| [XBTCRefCountedResource AddRef](./methods/xbtcrefcountedresource_addref.md) | Increments the refcount and returns the new value. |  
| [XBTCRefCountedResource Release](./methods/xbtcrefcountedresource_release.md) | Decrements the refcount and returns the new value. If the new value is 0, the object is deleted. |  
| [XBTCRefCountedResource constructor](./methods/xbtcrefcountedresource_xbtcrefcountedresource.md) | Reserved for internal use. |  
  
  
<a id="remarksSection"></a>

## Remarks  
  
`XBTCRefCountedResource` manages the stored number of references.  
For more information about adding a reference, see [XBTCRefCountedResource_AddRef](./methods/xbtcrefcountedresource_addref.md).  
For more information about releasing a reference, see [XBTCRefCountedResource_Release](./methods/xbtcrefcountedresource_release.md).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


