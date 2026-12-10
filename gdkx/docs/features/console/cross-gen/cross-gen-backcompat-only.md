---
author: M-Stahl
title: "Backcompat only titles"
description: "Guidance for titles that will only be playable via backward compatibility on the Xbox Series consoles"
kindex:
- Cross-gen backcompat
- Cross-generation backcompat
- backward compatibility
- backcompat
ms.author: bunmiogidan
ms.topic: article
edited: 10/31/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Cross-generation gaming through backward compatibility only

If you have an existing or new Microsoft Game Development Kit (GDK) title and you don't plan to ship a separate Xbox Series X&#124;S native version of the game for the Xbox Series consoles, the title will still be playable on Xbox Series X&#124;S via backward compatibility. In backward compatibility mode, the title will run on the Xbox Series consoles at parity with the Xbox One hardware and will not be able to take advantage of any of the advanced features of the newer console.

> [!NOTE]
> When a Microsoft Game Development Kit (GDK) title has set `TargetDeviceFamily="XboxOne"` in it's [MicrosoftGame.Config](../features\common\game-config/MicrosoftGameConfig-Overview.md) and is run on a Xbox Series consoles device, it ignores the `SMTEnabled` flag and always runs with SMT disabled.

You can alternatively ship a separate native Xbox Series X&#124;S version of your title that would take full advantage of the advanced features of the Xbox Series consoles. See [Dual SKU cross generation games](./cross-gen-dual-sku.md).

## Development steps

Make sure you are using the June 2020 GDK or newer.

Set up your project to target the Xbox One device family. In the MicrosoftGame.config file, set `TargetDeviceFamily="XboxOne"`. See [MicrosoftGame.Config overview](../features\common\game-config/MicrosoftGameConfig-Overview.md).

Set other optional settings in MicrosoftGame.config:
XboxCompatibility

## Validation Steps

It is important to test your Xbox One title and ensure that it will perform well for players when enjoyed on Xbox Series X&#124;S consoles.

### Deploy to a Xbox Series consoles dev kit

Use any deployment method to deploy your title to a Xbox Series consoles dev kit for iteration, testing and debugging. See [Deploying your title to your Xbox dev kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md).

### Memory configurations and testing your title

There are multiple Console Modes and memory profiles you can set for testing your title on the console on a Xbox Series X&#124;S dev kit. For example, Console Modes will allow you to emulate various console family devices with corresponding memory footprints. The default Console Mode setting (Scarlett Iteration Mode) is for daily development work, and you can change to Anaconda or Lockhart modes to emulate your title running on a corresponding retail console. See [Configuring memory for your title and dev kit](../memory/system-memory-tooling.md) for more details.

## Packaging

Follow the same instructions as usual for packaging your Xbox One title. See [Overview of packaging](../features\common\packaging\overviews/packaging.md).

## For ERA titles see also

[Microsoft Game Development Kit porting guide for Xbox One](../../../gdk-dev/console-dev/porting/era/porting-guide-for-existing-ERA.md)  
[Upgrading your Xbox One XDK title on Xbox Series Devices](../../../gdk-dev/console-dev/overviews/upgrading-xbox-one-xdk-titles-on-scarlett.md)  

## See also

 [Dual SKU overview](cross-gen-dual-sku.md)  
 [Microsoft Game Development Kit console modes](../archive/console-modes-toc.md)  
 [Configuring memory for your title and dev kit](../memory/system-memory-tooling.md)  
 [Configuring (xbconfig.exe)](../../../tools/tools-console/commandlinetools/xbconfig.md)  
 [Rebooting (xbreboot.exe)](../../../tools/tools-console/commandlinetools/xbreboot.md)  
 


