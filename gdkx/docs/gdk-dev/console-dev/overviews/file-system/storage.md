---
author: aablackm
title: "Developer storage with the Microsoft Game Development Kit"
description: "This topic describes how developer storage is laid out with the Microsoft Game Development Kit (GDK)."
kindex:
- Storage
- Retail Drives
- Development Drives
- External Drives
- Unified Scratch Drive
ms.author: cpick
ms.topic: article
edited: 10/07/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Developer storage with the Microsoft Game Development Kit  
  
We have altered the way storage is presented to developers in the Microsoft Game Development Kit (GDK).

## Unified scratch drive

We have combined the *system* and *title* scratch drives into a single drive that is always mounted and available in both the System OS and Game OS. This simplifies file access and prevents some reliability issues and potential confusion caused by shuttling the title scratch drive between the System and Game OS.

> [!NOTE]
> The TitleScratch share will still exist in File Explorer view for the console and will be addressable via "\\\<ip address\>\TitleScratch". However, this is for backward compatibility with ERA development on the console. 
If the Game OS is running, this share will be mounted in the System OS and will not be visible in the title. Use the unified scratch drive instead.

## All drives share a file system

Additionally, for simplicity, we added the *D:\Drives* folder in system scratch that is a mount point for all the drives attached to the system. For example, on an Xbox One S dev kit console with no external drives attached, you will see the following:

`D:\Drives\Retail`

While on an Xbox One X and Xbox Series X Dev Kit dev kit, you will see

`D:\Drives\Retail`

`D:\Drives\Development`

allowing easy access to both internal drives.

When you add additional external drives, they are mounted here as `D:\Drives\Ext1`, and so on.

> [!NOTE]
> When adding an external drive to an Xbox One or Xbox One S dev kit, it will show up as `D:\Drives\Development` instead of `D:\Drives\Ext1`. Subsequent external drives will be enumerated as `D:\Drives\Ext1` and so on.

## Drive Types

Each drive in *D:\Drives* is mapped to a physical hard drive. The mapping is based on the dev kit type and can be seen below:

* Xbox One dev kit: `D:\Drives\Retail` is mapped to the internal HDD. Plugging in an external HDD will map it to `D:\Drives\Development` and then subsequent ones will map to `D:\Drives\Ext1` and so on.
* Xbox One S dev kit: `D:\Drives\Retail` is mapped to the internal HDD. Plugging in an external HDD will map it to `D:\Drives\Development` and then subsequent ones will map to `D:\Drives\Ext1` and so on.
* Xbox One X test kit: `D:\Drives\Retail` is mapped to the internal HDD. Plugging in an external HDD will map it to `D:\Drives\Development` and then subsequent ones will map to `D:\Drives\Ext1` and so on.
* Xbox One X dev kit: `D:\Drives\Retail` is mapped to the internal retail HDD. `D:\Drives\Development` is mapped to the internal development NVMe SSD. Plugging in an external HDD will map it to `D:\Drives\Ext1` and so on.
* Xbox Series X&#124;S dev kit: `D:\Drives\Retail` is mapped to the internal retail NVMe SSD. `D:\Drives\Development` is mapped to the internal development NVMe SSD. Plugging in an external HDD will map it to `D:\Drives\Ext1` and so on.

## See also

[Xbox game development: environment and tools](../_content/TOC.md)  
[Deploying your title to your Xbox dev kit](../../dev-kits/concepts/deployment.md)

