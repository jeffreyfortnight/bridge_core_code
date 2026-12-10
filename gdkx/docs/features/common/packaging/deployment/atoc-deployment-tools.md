---
author: M-Stahl
title: "Tools for streaming installation (contents)"
description: "This section presents the tools and schemas that are related to the streaming installation of titles."
kindex:
- Tools for Streaming Installation
ms.author: dmcmahon
ms.topic: reference
edited: 08/03/2026
ms.date: '08/03/2026'
permissioned-type: public
---

# Tools for streaming installation

This section presents the tools and schemas that are related to the streaming installation of titles.

   

## Packaging tools
  
[Deployment package schema](./atoc-deployment-schema.md)  
  
Describes the mapping file used as input for the makepkg tool. The file has three allowed elements that describe the contents of a package: Package, Chunk, and File. These elements describe the overall package, individual streamable segments of a package (chunks), and the files in each of those chunks.  

  
[Make package resource index (makepri.exe)](./makepri.md)  
Creates, dumps, and performs utility functions on package resource index (PRI) files.
  
  
[Make package (makepkg.exe)](./makepkg.md)  
Creates application packages in XVC, MSIXVC, and MSIXVC2 formats. The tool includes built-in Partner Center uploads and validation-only mode.
  
  
[Split package (splitpkg.exe)](./splitpkg.md)
Splits existing application packages into smaller components.
  
  
[packageutil.exe](./packageutil.md)  
Inspects, compares, and extracts content from XVC, MSIXVC, and MSIXVC2 package files.
  


