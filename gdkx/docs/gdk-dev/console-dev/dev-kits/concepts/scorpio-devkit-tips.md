---
author: aablackm
title: "Getting the most out of your Xbox One&nbsp;X Dev Kit"
description: "Summarizes the latest improvements that have been made to the Xbox developer experience, and explains how to most effectively use your Xbox One&nbsp;X Dev Kit.  "
ms.assetid: a0427771-a1ba-56b4-f871-24bff5313433
kindex: Getting the most out of your Xbox One X Dev Kit
ms.topic: article
edited: 01/08/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Getting the most out of your Xbox One&nbsp;X Dev Kit

This topic summarizes the latest improvements that we've made to the Xbox developer experience and explains how to use them to get the most of your Xbox One&nbsp;X Dev Kit. Ensure that you're using the latest tools and techniques. Many of these productivity improvements work for all dev kits, not just Xbox One&nbsp;X Dev Kits, and so everyone in your studio can benefit from them.


* [Tools for the Xbox One&nbsp;X Dev Kit](#ID4ELC)
* [Keeping your dev kit up to date](#ID4EQE)
* [Scripting setup and configuration of your Xbox Development Kit](#ID4ESF)
* [Xbox One&nbsp;X Dev Kit settings](#ID4E6G)
* [Using the front panel display](#ID4EZH)
   
   
   
   

<a id="ID4EPB"></a>



<a id="ID4ELC"></a>

## Tools for the Xbox One&nbsp;X Dev Kit

All the existing Xbox [development environment tools](../_content/TOC.md) work with your Xbox One&nbsp;X Dev Kit. We recommend that you take a look at the latest improvements to the following tools.

* [Developer Home on the console (Dev Home)](../tools\tools-console\devhome/devhome.md): The default Home experience on all dev kits. You can use it to manage and configure your dev kit, manage users, and launch titles.
* [Xbox Manager](../tools\tools-console\xbom/xbom.md): A development PC GUI tool for managing dev kits and groups of dev kits.
* [Xbox Device Portal (Windows Device Portal on Xbox)](../tools\tools-console\wdp/wdp.md): A browser-based tool for managing dev kits. You can use any browser on any device (including your smartphone) to remotely manage your dev kit.
* [PIX](../tools\tools-console\pix/pix.md): A performance tuning and debugging tool. The new version of PIX incudes many improvements that help you quickly analyze performance issues in your title.

<a id="ID4EQE"></a>

## Keeping your Xbox Development Kit up to date

The [OS recovery update settings](../tools\tools-console\devhome/devhome-settings.md) pane in Dev Home allows you to opt in to automatic updates of your dev kit OSâ€”just like on retail consoles. We recommend that you opt in to automatic updates because this makes it easy to keep your dev kit up to date with the latest recovery. Automatic updates are on by default for all Xbox One&nbsp;X Dev Kits. If you prefer to update your dev kit recovery manually, select the appropriate option in the Dev Home **OS recovery update settings** pane.

<a id="ID4ESF"></a>

## Scripting setup and configuration of your dev kit

You can use scripts to set up and configure all of your dev kits. Use this feature for initial setup of your dev kit (the Out of Box Experience ) and for updating your dev kit on a regular basis. For more information, see [Configuring your Development Kit with an unattended setup script](../../xbox-config-across-studio/unattended-setup-script.md).

Here are some useful things that you can do with scripts.

* Install console recovery updates automatically from a network share.
* Install the daily builds of your title onto a set of Xbox Development Kits.
* Build custom scripts for the Xbox One&nbsp;X Dev Kit front panel buttons.

<a id="ID4E6G"></a>

## Xbox One&nbsp;X Dev Kit settings

To understand how to configure Xbox One X-specific Dev Kit features such as [console modes](./using-console-modes.md), or which hard drive to deploy to, or how to set the amount of memory available for your title, see the Settings page in [Xbox Manager](../tools\tools-console\xbom/manager-tool-console-settings.md), [Xbox Device Portal](../tools\tools-console\wdp/windows-device-portal-on-xbox-settings.md), or [Dev Home](../tools\tools-console\devhome/devhome-settings.md).   

<a id="ID4EZH"></a>

## Using the front panel display

The front panel of the Xbox One&nbsp;X Dev Kit has a 256 Ã— 64 pixel OLED display, and a directional button that's used for navigation between screens. The front panel also has five programmable buttons, each with an associated LED. You can assign each button to a debugging script&mdash;either a built-in script, or one of your own custom scripts. You can then call the [XFrontPanelDisplay](../reference\devkit\xfrontpaneldisplay/xfrontpaneldisplay_members.md) APIs to use the front panel from your title. For more information, see [Using the front panel display](./scorpio-frontpanel.md).

<a id="ID4EQAAC"></a>


<a id="ID4E6AAC"></a>


<a id="ID4EWBAC"></a>


<a id="ID4EHCAC"></a>

## Reference API documentation

- [Xfrontpaneldisplay (API contents)](../reference\devkit\xfrontpaneldisplay/xfrontpaneldisplay_members.md)


